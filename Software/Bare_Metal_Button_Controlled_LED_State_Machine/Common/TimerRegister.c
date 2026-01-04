#include "Callbacks.h"
#include <Callbacks.h>
#include <TimerRegister.h>


typedef struct tsTimerRegister_Slot{
	volatile uint32_t *Timer;
}sTimerRegister_Slot;

#define TIMER_REGISTER_MAX_COUNT_TIMER						10

static sTimerRegister_Slot TimerRegister_Slots[TIMER_REGISTER_MAX_COUNT_TIMER];

void TimerRegister_HALSystem1msTick(uintptr_t Source, uintptr_t Destination, eCALLBACKS_Types CallbackType);

void TimerRegister_SetupUnit(void)
{
	//Reset all Slots
	memset(TimerRegister_Slots, 0, sizeof(TimerRegister_Slots));
	if(!CALLBACKS_AddCallbackFunction(0U, 0U, CALLBACKS_TYPE_1MS_SYSTICK_CALLBACK, TimerRegister_HALSystem1msTick)){
		while(1);
	}
}

void TimerRegister_Executer(void){
	//Nothing to do here.
}

bool TimerRegister_ConnectTimer(volatile uint32_t *RegisterTimer)
{
	for(int i = 0; i < TIMER_REGISTER_MAX_COUNT_TIMER; i++){
		if(TimerRegister_Slots[i].Timer == NULL){
			TimerRegister_Slots[i].Timer = RegisterTimer;
			return true;
		}
	}
	return false;
}

bool TimerRegister_DisconnectTimer(volatile uint32_t *RegisterTimer)
{
	if(RegisterTimer == NULL){
		return false;
	}
	//Search all slots
	for(int i = 0; i < TIMER_REGISTER_MAX_COUNT_TIMER; i++){
		//If Timer's adress matches and it is used then mark using as slot and Timer adress empty, so slot will be deleted and function returns true.
		if(TimerRegister_Slots[i].Timer == RegisterTimer){
			TimerRegister_Slots[i].Timer = NULL;
			return true;
		}
	}
	//If could not find return false
	return false;
}

void TimerRegister_HALSystem1msTick(uintptr_t Source, uintptr_t Destination, eCALLBACKS_Types CallbackType)
{
	if(CallbackType != CALLBACKS_TYPE_1MS_SYSTICK_CALLBACK){
		return;
	}
    // Enter whole arrays
	for (int i = 0; i < TIMER_REGISTER_MAX_COUNT_TIMER; i++) {
        // If Timer exists increase it
		if (TimerRegister_Slots[i].Timer != NULL) {
			(*TimerRegister_Slots[i].Timer)++;
		}
	}
}
