#include "Monitoring.h"
#include "UART.h"
#include "LED.h"
#include "Button.h"

struct sMONITORING_Params{
	sUART_ChannelHandle *UART_ChannelHandle;
}MONITORING_Params;

sMONITORING_Result MONITORING_Result;

void MONITORING_SetupUnit(void)
{
	sUART_ChannelSettings UART_ChannelSettings;
	UART_ChannelSettings.UARTChannel = &huart3;
	UART_ChannelSettings.TxBufferSize = 128;
	MONITORING_Params.UART_ChannelHandle = UART_SetupUnit(&UART_ChannelSettings);

	MONITORING_Result.ReadyToSendMonitor = false;
}


void MONITORING_Executer(void)
{
	UART_Executer(MONITORING_Params.UART_ChannelHandle);
}

void MONITORING_SendLog(const char *LogString, uint8_t Value, bool IncludeValue)
{
	char TempBuffer[64];
	if(IncludeValue){
		snprintf(TempBuffer, sizeof(TempBuffer), "%s %%%d\r\n", LogString, Value);
	}
	else{
		snprintf(TempBuffer, sizeof(TempBuffer), "%s \r\n", LogString);
	}
	UART_WriteData(MONITORING_Params.UART_ChannelHandle, (uint8_t*)TempBuffer);
}
