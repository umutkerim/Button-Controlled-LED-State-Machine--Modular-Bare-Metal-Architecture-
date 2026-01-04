#ifndef __TIMERREGISTER_H__
#define __TIMERREGISTER_H__

#include "Libraries.h"

void TimerRegister_SetupUnit(void);
void TimerRegister_Executer(void);
bool TimerRegister_ConnectTimer(volatile uint32_t *RegisterTimer);

#endif /* __TIMERREGISTER_H__ */
