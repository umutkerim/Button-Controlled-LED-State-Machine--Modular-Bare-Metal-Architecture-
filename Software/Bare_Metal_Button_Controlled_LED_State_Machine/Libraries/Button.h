#ifndef __BUTTON_H__
#define __BUTTON_H__

#include "Libraries.h"

typedef enum teBUTTONS_ButtonsState{
	BUTTONS_STATE_IDLE,
	BUTTONS_STATE_DOWN_BUTTON_PUSHING,
	BUTTONS_STATE_UP_BUTTON_PUSHING,
	BUTTONS_STATE_BOTH_BUTTON_PUSHING
}eBUTTONS_ButtonsState;


typedef struct tsBUTTONS_Result{
	eBUTTONS_ButtonsState ButtonsState;
}sBUTTONS_Result;

extern sBUTTONS_Result Buttons_Result;

void BUTTON_SetupUnit(void);
void BUTTON_Executer(void);







#endif /* __BUTTON_H__ */
