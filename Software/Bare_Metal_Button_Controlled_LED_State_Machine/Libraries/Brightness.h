#ifndef __BRIGHTNESS_H__
#define __BRIGHTNESS_H__

#include "Libraries.h"
#include "tim.h"

typedef struct tsBRIGHTNESS_Result{
	uint8_t PercentageBrightness;
	bool IsResultChanged; //If Brightness change then this one must be true for executer and setting new CCR value in PWM.
}sBRIGHTNESS_Result;

extern sBRIGHTNESS_Result BRIGHTNESS_Result;

void BRIGHTNESS_SetupUnit(TIM_HandleTypeDef *htim, uint32_t TimerChannel);
void BRIGHTNESS_Executer(void);

#endif /* __BRIGHTNESS_H__ */
