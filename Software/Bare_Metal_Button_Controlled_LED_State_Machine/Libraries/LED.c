#include "TimerRegister.h"
#include "LED.h"
#include "Brightness.h"
#include "Monitoring.h"

struct sLED_Params{
	volatile uint32_t LEDTick;
}LED_Params;

const char* const LED_ModeNames[] = {
		"IDLE.",			// 0 - 5 char
		"1Hz.",				// 1 - 4 char
		"2Hz.",				// 2 - 4 char
		"10Hz.",			// 3 - 5 char
		"Brightness."		// 4 - 11 char
};

sLED_Results LED_Results;

void LED_ChangePeriod(void);
void LED_ChangeBrightnessLevel(eLED_Brightness Brightness);

void LED_SetupUnit(void)
{
	LED_Params.LEDTick = 0;
	if(!TimerRegister_ConnectTimer(&LED_Params.LEDTick)){
		while(1);
	}
	LED_Results.LedCurrentMode = LED_STATE_IDLE;
	LED_Results.NewEnteredBrightnessMode = false;
	LED_Results.LedBrightness = LED_BRIGHTNESS_NO_CHANGE;
}

void LED_Executer(void)
{
	switch(LED_Results.LedCurrentMode){
		case(LED_STATE_IDLE):
			BRIGHTNESS_Result.PercentageBrightness = 0;
			BRIGHTNESS_Result.IsResultChanged = false;
			LED_Params.LEDTick = 0;
			if(MONITORING_Result.ReadyToSendMonitor){
				MONITORING_Result.ReadyToSendMonitor = false;
				MONITORING_SendLog(LED_ModeNames[LED_Results.LedCurrentMode], 0, false);
			}
			break;
		case(LED_STATE_1HZ):
			// Hz = 1 / s; 500ms on 500ms off; 500ms+500ms=1000ms = 1s
			// 1 Hz = 1 / 1s
			if(LED_Params.LEDTick >= 500){
				LED_ChangePeriod();
				LED_Params.LEDTick = 0;
			}
			if(MONITORING_Result.ReadyToSendMonitor){
				MONITORING_Result.ReadyToSendMonitor = false;
				MONITORING_SendLog(LED_ModeNames[LED_Results.LedCurrentMode], 0, false);
			}
			break;
		case(LED_STATE_2HZ):
			//Hz = 1 / s; 250ms on 250ms off; 250ms + 250ms = 500ms = 0.5s
			if(LED_Params.LEDTick >= 250){
				LED_ChangePeriod();
				LED_Params.LEDTick = 0;
			}
			if(MONITORING_Result.ReadyToSendMonitor){
				MONITORING_Result.ReadyToSendMonitor = false;
				MONITORING_SendLog(LED_ModeNames[LED_Results.LedCurrentMode], 0, false);
			}
			break;
		case(LED_STATE_10HZ):
			//Hz = 1 / s; 50ms on  50ms off; 50ms + 50ms = 100 = 0.1s
			if(LED_Params.LEDTick >= 50){
				LED_ChangePeriod();
				LED_Params.LEDTick = 0;
			}
			if(MONITORING_Result.ReadyToSendMonitor){
				MONITORING_Result.ReadyToSendMonitor = false;
				MONITORING_SendLog(LED_ModeNames[LED_Results.LedCurrentMode], 0, false);
			}
			break;
		case(LED_STATE_BRIGHTNESS):
			//If this state activated when Percentage value is 0, make it 100. This is for safety and only check one time if code new enter this case.
			if((BRIGHTNESS_Result.PercentageBrightness != 100) && (LED_Results.NewEnteredBrightnessMode)){
				BRIGHTNESS_Result.PercentageBrightness = 100;
				BRIGHTNESS_Result.IsResultChanged = true;
				LED_Results.NewEnteredBrightnessMode = false;
			}
			LED_ChangeBrightnessLevel(LED_Results.LedBrightness);
			if(LED_Results.LedBrightness != LED_BRIGHTNESS_NO_CHANGE){
				LED_Results.LedBrightness = LED_BRIGHTNESS_NO_CHANGE;
			}
			if(MONITORING_Result.ReadyToSendMonitor){
				MONITORING_Result.ReadyToSendMonitor = false;
				MONITORING_SendLog(LED_ModeNames[LED_Results.LedCurrentMode], BRIGHTNESS_Result.PercentageBrightness, true);
			}
			break;
		default:
			break;
	}
}

void LED_ChangeBrightnessLevel(eLED_Brightness Brightness)
{
	if(Brightness == LED_BRIGHTNESS_INCREASE){
		if(BRIGHTNESS_Result.PercentageBrightness >= 100){
			BRIGHTNESS_Result.PercentageBrightness = 100; // No change.
			BRIGHTNESS_Result.IsResultChanged = false;
		}
		else{
			BRIGHTNESS_Result.PercentageBrightness = BRIGHTNESS_Result.PercentageBrightness + 10;
			BRIGHTNESS_Result.IsResultChanged = true;
		}
	}
	else if(Brightness == LED_BRIGHTNESS_DECREASE){
		if(BRIGHTNESS_Result.PercentageBrightness <= 20){
			BRIGHTNESS_Result.PercentageBrightness = 20; // No change;
			BRIGHTNESS_Result.IsResultChanged = false;
		}
		else{
			BRIGHTNESS_Result.PercentageBrightness = BRIGHTNESS_Result.PercentageBrightness - 10;
			BRIGHTNESS_Result.IsResultChanged = true;
		}
	}
}

void LED_ChangePeriod(void)
{
	if(BRIGHTNESS_Result.PercentageBrightness == 100){
		BRIGHTNESS_Result.PercentageBrightness = 0;
		BRIGHTNESS_Result.IsResultChanged = true;
	}
	else{
		BRIGHTNESS_Result.PercentageBrightness = 100;
		BRIGHTNESS_Result.IsResultChanged = true;
	}
}



/*
void LED_ModeChange(eLED_Modes *LedCurrentMode)
{
	switch(*LedCurrentMode){
		case(LED_STATE_IDLE):
			*LedCurrentMode = LED_STATE_1HZ;
			break;
		case(LED_STATE_1HZ):
			*LedCurrentMode = LED_STATE_2HZ;
			break;
		case(LED_STATE_2HZ):
			*LedCurrentMode = LED_STATE_10HZ;
			break;
		case(LED_STATE_10HZ):
			*LedCurrentMode = LED_STATE_IDLE;
			break;
		case(LED_STATE_BRIGHTNESS):
	}
}

void LED_OnOff(eLED_Modes *LedCurrentMode)
{
	if(*LedCurrentMode != LED_STATE_IDLE){
		*LedCurrentMode = LED_STATE_IDLE;
	}
	else{
		*LedCurrentMode = LED_STATE_1HZ;
	}
}
*/
