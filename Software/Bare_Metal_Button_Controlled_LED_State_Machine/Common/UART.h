#ifndef __UART_H__
#define __UART_H__

#include "Libraries.h"
#include "usart.h"

typedef struct tsUART_ChannelSettings{
	UART_HandleTypeDef *UARTChannel;
	uint16_t TxBufferSize;
	//uint16_t RxBufferSize;
}sUART_ChannelSettings;

typedef struct tsUART_ChannelHandle{
	struct{
		sUART_ChannelSettings UART_ChannelSettings;
		struct{
			uint8_t TxBuffer[128];
			volatile uint32_t TransmitTiming;
			bool TransmitDataReady;
			uint16_t ReadIndex;
			uint16_t WritingIndex;
		}TxParams;
		/*
		 ** No need Rx in this project, UART adjusted for only Tx!!!!!
		struct{
			uint8_t *RxBuffer;
			uint16_t ReadIndex;
		}RxParams;
		*/
	}Private;
	//struct{
		//Nothing here
	//}Public;
}sUART_ChannelHandle;


sUART_ChannelHandle* UART_SetupUnit(sUART_ChannelSettings *Settings);
void UART_Executer(sUART_ChannelHandle *UART_Handle);
void UART_WriteData(sUART_ChannelHandle *Handle, uint8_t *pData);
#endif /* __UART_H__ */
