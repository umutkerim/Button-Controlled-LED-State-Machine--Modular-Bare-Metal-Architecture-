#ifndef __LED_H__
#define __LED_H__

#include "Libraries.h"

typedef enum teLED_Modes{
	LED_STATE_IDLE,
	LED_STATE_1HZ,
	LED_STATE_2HZ,
	LED_STATE_10HZ,
	LED_STATE_BRIGHTNESS
}eLED_Modes;

typedef enum teLED_Brightness{
	LED_BRIGHTNESS_NO_CHANGE,
	LED_BRIGHTNESS_INCREASE,
	LED_BRIGHTNESS_DECREASE
}eLED_Brightness;

typedef struct tsLED_Results{
	eLED_Modes LedCurrentMode;
	eLED_Brightness LedBrightness;
	bool NewEnteredBrightnessMode;
}sLED_Results;

extern sLED_Results LED_Results;

void LED_SetupUnit(void);
void LED_Executer(void);
//void LED_ModeChange(eLED_Modes *LedCurrentMode);
//void LED_OnOff(eLED_Modes *LedCurrentMode);

#endif /* __LED_H__ */
