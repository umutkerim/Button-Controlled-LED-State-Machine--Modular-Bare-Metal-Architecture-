#ifndef __MONITORING_H__
#define __MONITORING_H__

#include "Libraries.h"
#include "UART.h"

typedef struct tsMONITORING_Result{
	bool ReadyToSendMonitor;
}sMONITORING_Result;

extern sMONITORING_Result MONITORING_Result;

void MONITORING_SetupUnit();
void MONITORING_Executer();
void MONITORING_SendLog(const char *LogString, uint8_t Value, bool IncludeValue);


#endif /* __MONITORING_H__ */
