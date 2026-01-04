#include "Brightness.h"

struct sBRIGTNESS_Params{
	TIM_HandleTypeDef *BrightnessPWMTimer; //Link it with htim3
	uint32_t BrightnessPWMChannel; // Link it with htim Channel 1
	uint32_t Period;
	uint32_t CCRValue; // Scaled brightness value to set in hardware.
}BRIGHTNESS_Params;

sBRIGHTNESS_Result BRIGHTNESS_Result;

void BRIGHTNESS_SetupUnit(TIM_HandleTypeDef *htim, uint32_t TimerChannel)
{
	BRIGHTNESS_Params.BrightnessPWMTimer = htim;
	BRIGHTNESS_Params.BrightnessPWMChannel = TimerChannel;
	//Get Autoreload here.
	BRIGHTNESS_Params.Period = __HAL_TIM_GET_AUTORELOAD(BRIGHTNESS_Params.BrightnessPWMTimer);
	// First beginning, I would like LED to not shine for LED_STATE_IDLE.
	BRIGHTNESS_Result.PercentageBrightness = 0;
	//Scale CCR in percentage.
	BRIGHTNESS_Params.CCRValue = (BRIGHTNESS_Result.PercentageBrightness * BRIGHTNESS_Params.Period) / 100;
	//Send it to Hardware.
	__HAL_TIM_SET_COMPARE(BRIGHTNESS_Params.BrightnessPWMTimer, BRIGHTNESS_Params.BrightnessPWMChannel, BRIGHTNESS_Params.CCRValue);
	//Everything is ready now start PWM.
	HAL_TIM_PWM_Start(BRIGHTNESS_Params.BrightnessPWMTimer, BRIGHTNESS_Params.BrightnessPWMChannel);
	BRIGHTNESS_Result.IsResultChanged = false;
}

void BRIGHTNESS_Executer(void)
{
	if(BRIGHTNESS_Result.IsResultChanged){
		//Calculate new CCRValue.
		BRIGHTNESS_Params.CCRValue = (BRIGHTNESS_Result.PercentageBrightness * BRIGHTNESS_Params.Period) / 100;
		//Set new CCRValue in Hardware.
		__HAL_TIM_SET_COMPARE(BRIGHTNESS_Params.BrightnessPWMTimer, BRIGHTNESS_Params.BrightnessPWMChannel, BRIGHTNESS_Params.CCRValue);
		//Change flag so do nt have to do same thing permanently.
		BRIGHTNESS_Result.IsResultChanged = false;
	}
}
