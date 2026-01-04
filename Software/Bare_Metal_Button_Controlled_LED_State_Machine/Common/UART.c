#include "UART.h"
#include "TimerRegister.h"
#include "Callbacks.h"

static sUART_ChannelHandle UART_StaticHandle;

void UART_TxComplatedCallback(uintptr_t Source, uintptr_t Destination ,eCALLBACKS_Types CallbackType);
void UART_RxComplatedCallback(uintptr_t Source, uintptr_t Destination ,eCALLBACKS_Types CallbackType);


sUART_ChannelHandle* UART_SetupUnit(sUART_ChannelSettings *Settings)
{
	if(Settings->UARTChannel == NULL){
		while(1);
	}

	sUART_ChannelHandle* UART_Handle = &UART_StaticHandle;
	memset(UART_Handle, 0, sizeof(sUART_ChannelHandle));
	memcpy(&UART_Handle->Private.UART_ChannelSettings, Settings, sizeof(sUART_ChannelSettings));

	UART_Handle->Private.TxParams.ReadIndex = 0;
	UART_Handle->Private.TxParams.WritingIndex = 0;
	UART_Handle->Private.TxParams.TransmitDataReady = false;
	UART_Handle->Private.TxParams.TransmitTiming = 0;
	if(!TimerRegister_ConnectTimer(&UART_Handle->Private.TxParams.TransmitTiming)){
		while(1);
	}
	if(!CALLBACKS_AddCallbackFunction((uintptr_t)Settings->UARTChannel,(uintptr_t) UART_Handle->Private.UART_ChannelSettings.UARTChannel, CALLBACKS_TYPE_UART_TX_CPLT_CALLBACK, UART_TxComplatedCallback)){
		while(1);
	}
	return UART_Handle;
}

void UART_Executer(sUART_ChannelHandle *UART_Handle)
{
	if(UART_Handle->Private.TxParams.TransmitDataReady && UART_Handle->Private.TxParams.WritingIndex > UART_Handle->Private.TxParams.ReadIndex){
		UART_Handle->Private.TxParams.TransmitDataReady = false;
	    uint16_t SizeToSend = UART_Handle->Private.TxParams.WritingIndex - UART_Handle->Private.TxParams.ReadIndex;
		HAL_UART_Transmit_IT(UART_Handle->Private.UART_ChannelSettings.UARTChannel, &UART_Handle->Private.TxParams.TxBuffer[UART_Handle->Private.TxParams.ReadIndex], SizeToSend);
		UART_Handle->Private.TxParams.ReadIndex += SizeToSend;
		UART_Handle->Private.TxParams.TransmitTiming = 0;
	}
	else{
		//If in 5 seconds couldn't send a message then abort the Transmit IT and zero every Tx parameters.
		if(UART_Handle->Private.TxParams.TransmitTiming > 5000){
			HAL_UART_AbortTransmit_IT(UART_Handle->Private.UART_ChannelSettings.UARTChannel);
			UART_Handle->Private.TxParams.TransmitTiming = 0;
			UART_Handle->Private.TxParams.TransmitDataReady = false;
			UART_Handle->Private.TxParams.WritingIndex = 0;
			UART_Handle->Private.TxParams.ReadIndex = 0;
		}
	}
}

void UART_WriteData(sUART_ChannelHandle *Handle, uint8_t *pData)
{
	if(Handle == NULL || pData == NULL){
		return;
	}

	uint16_t DataLength = (uint16_t)strlen((char*) pData);
	if(DataLength > Handle->Private.UART_ChannelSettings.TxBufferSize){
		while(1); // For debug.
	}
	if ((Handle->Private.TxParams.WritingIndex + DataLength) < 128) {
	    memcpy(&Handle->Private.TxParams.TxBuffer[Handle->Private.TxParams.WritingIndex], pData, DataLength);
	    Handle->Private.TxParams.WritingIndex += DataLength;
	    Handle->Private.TxParams.TransmitDataReady = true;
	}
}

void UART_SendDataPollingMethod(sUART_ChannelHandle *Source, uint8_t *pData, uint16_t DataSize, uint32_t Timeout)
{
	HAL_UART_Transmit(Source->Private.UART_ChannelSettings.UARTChannel, pData, DataSize, Timeout);
}

void UART_TxComplatedCallback(uintptr_t Source, uintptr_t Destination ,eCALLBACKS_Types CallbackType)
{
	sUART_ChannelHandle *Slot = (sUART_ChannelHandle*) Destination;
	if(Slot != NULL){
		//Data has sent. Tx is not busy and time is 0 now.
		if(Slot->Private.TxParams.ReadIndex >= Slot->Private.TxParams.WritingIndex){
			Slot->Private.TxParams.WritingIndex = 0;
			Slot->Private.TxParams.ReadIndex = 0;
			Slot->Private.TxParams.TransmitDataReady = false;
		}
		else{
			Slot->Private.TxParams.TransmitDataReady = true;
		}
		Slot->Private.TxParams.TransmitTiming = 0;
	}
}
/*
void UART_RxComplatedCallback(uintptr_t Source, uintptr_t Destination ,eCALLBACKS_Types CallbackType)
{

}
*/
