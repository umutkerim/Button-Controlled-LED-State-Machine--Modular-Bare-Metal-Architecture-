#include "Button.h"
#include "TimerRegister.h"
#include "Digital_IO.h"
#include "LED.h"
#include "Monitoring.h"
#include "main.h" // Icluded here to reach name of pins and ports.


struct sBUTTONS_Params{
	struct{
		volatile uint32_t ButtonTimer;
		volatile bool IsButtonPressed;
	}UpButton;
	struct{
		volatile uint32_t ButtonTimer;
		volatile bool IsButtonPressed;
	}DownButton;
	bool ButtonsSystemLocked; // If user press more than seconds which defined below, will protect statement. One change per pressing except for brightness changing.
}BUTTONS_Params;

#define BUTTON_PRESSED_TIMER_FOR_LED_MODE_HZ_CHANGE					150 // 0.15 second = 150 ms
#define BUTTON_PRESSED_TIMER_FOR_BRIGHTNESS_CHANGE					150 // 0.15 second = 150 ms
#define BUTTON_PRESSED_TIMER_FOR_LED_ON_OFF							1000 // 1 second = 1000 ms
#define BUTTON_PRESSED_TIMER_FOR_UART								3000 // 3 seconds = 3000 ms

#define BUTTON_BOTH_PRESSED_MORE_THAN_1_LESS_THAN_3_SECS			((BUTTONS_Params.UpButton.ButtonTimer >= BUTTON_PRESSED_TIMER_FOR_LED_ON_OFF) && \
																	 (BUTTONS_Params.UpButton.ButtonTimer < BUTTON_PRESSED_TIMER_FOR_UART) && \
																	 (BUTTONS_Params.DownButton.ButtonTimer >= BUTTON_PRESSED_TIMER_FOR_LED_ON_OFF) && \
																	 (BUTTONS_Params.DownButton.ButtonTimer < BUTTON_PRESSED_TIMER_FOR_UART))

#define BUTTON_BOTH_PRESSED_MORE_THAN_3_SECS						(BUTTONS_Params.UpButton.ButtonTimer >= BUTTON_PRESSED_TIMER_FOR_UART) && (BUTTONS_Params.DownButton.ButtonTimer >= BUTTON_PRESSED_TIMER_FOR_UART)

sBUTTONS_Result BUTTONS_Result;

void BUTTON_SetupUnit(void)
{
	memset(&BUTTONS_Params, 0, sizeof(BUTTONS_Params));

	//If there is problem for connections for IO and Timers, I would like to see clearly so I put them in different if-else blocks.
	//Upper buttons parameters are linking.
	if(!TimerRegister_ConnectTimer(&BUTTONS_Params.UpButton.ButtonTimer)){
		while(1);
	}
	if(!DIGITALIO_AddIO(INPUT_UP_BUTTON_H_GPIO_Port, INPUT_UP_BUTTON_H_Pin, DIGITAL_IO_TYPE_INPUT, &BUTTONS_Params.UpButton.IsButtonPressed)){
		while(1);
	}
	//Down uttons parameters are linking.
	if(!TimerRegister_ConnectTimer(&BUTTONS_Params.DownButton.ButtonTimer)){
		while(1);
	}
	if(!DIGITALIO_AddIO(INPUT_DOWN_BUTTON_H_GPIO_Port, INPUT_DOWN_BUTTON_H_Pin, DIGITAL_IO_TYPE_INPUT, &BUTTONS_Params.DownButton.IsButtonPressed)){
		while(1);
	}
	// Second buttons connecting process is done here too, now initializing buttons state.
	BUTTONS_Result.ButtonsState = BUTTONS_STATE_IDLE;
}

void BUTTON_Executer(void)
{
	//Controlling 2 modes, In first mode kotrolling LED Modes. Second mode is brightness. To change modes both buttons must be pushed.
	switch(BUTTONS_Result.ButtonsState){
		case BUTTONS_STATE_IDLE:
			BUTTONS_Params.ButtonsSystemLocked = false;
			//It is hard to catch both buttons pressed as a human when compared microprocessor so we have to give priority to both buttons pressed state.
			if(BUTTONS_Params.DownButton.IsButtonPressed && BUTTONS_Params.UpButton.IsButtonPressed){
							BUTTONS_Result.ButtonsState = BUTTONS_STATE_BOTH_BUTTON_PUSHING;
			}
			else if(BUTTONS_Params.DownButton.IsButtonPressed){
				BUTTONS_Result.ButtonsState = BUTTONS_STATE_DOWN_BUTTON_PUSHING;
				BUTTONS_Params.UpButton.ButtonTimer = 0;
			}
			else if(BUTTONS_Params.UpButton.IsButtonPressed){
				BUTTONS_Result.ButtonsState = BUTTONS_STATE_UP_BUTTON_PUSHING;
				BUTTONS_Params.DownButton.ButtonTimer = 0;
			}
			else{
				BUTTONS_Params.DownButton.ButtonTimer = 0;
				BUTTONS_Params.UpButton.ButtonTimer = 0;
			}
			break;
		case BUTTONS_STATE_UP_BUTTON_PUSHING:
			//If down button pressed together with up button or down button pressed when up button has pressed already then go both button pressed.
			//This is for safety for what we try to do. Because if microprocessor catch up first while we want to push both buttons, we can not catch both
			//buttons state.
			if(BUTTONS_Params.DownButton.IsButtonPressed){
				BUTTONS_Result.ButtonsState = BUTTONS_STATE_BOTH_BUTTON_PUSHING;
				//Zero every timers and let buttons timers fresh start for new event.
				BUTTONS_Params.DownButton.ButtonTimer = 0;
				BUTTONS_Params.UpButton.ButtonTimer = 0;
				BUTTONS_Params.ButtonsSystemLocked = false;
				break; // Do not keep this case.
			}
			if(BUTTONS_Params.UpButton.IsButtonPressed){
				if((BUTTONS_Params.UpButton.ButtonTimer >= BUTTON_PRESSED_TIMER_FOR_LED_MODE_HZ_CHANGE) && (LED_Results.LedCurrentMode != LED_STATE_BRIGHTNESS) && (!BUTTONS_Params.ButtonsSystemLocked)){
					if(LED_Results.LedCurrentMode != LED_STATE_IDLE){
						if(LED_Results.LedCurrentMode != LED_STATE_10HZ){
							LED_Results.LedCurrentMode++;
						}
						else{
							LED_Results.LedCurrentMode = LED_STATE_1HZ;
						}
						BUTTONS_Params.UpButton.ButtonTimer = 0;
						BUTTONS_Params.ButtonsSystemLocked = true; //Lock Buttons system can not change Hz mode anymore until user stop pressing
					}
				}
				//Button system lock is unnecessary here so when use push button brightness can increase continuously.
				if((BUTTONS_Params.UpButton.ButtonTimer >= BUTTON_PRESSED_TIMER_FOR_BRIGHTNESS_CHANGE) && (LED_Results.LedCurrentMode == LED_STATE_BRIGHTNESS)){
					LED_Results.LedBrightness = LED_BRIGHTNESS_INCREASE;
					BUTTONS_Params.UpButton.ButtonTimer = 0;
				}
			}
			else{
				BUTTONS_Result.ButtonsState = BUTTONS_STATE_IDLE;
				BUTTONS_Params.UpButton.ButtonTimer = 0;
			}
			BUTTONS_Params.DownButton.ButtonTimer = 0;
			break;
		case BUTTONS_STATE_DOWN_BUTTON_PUSHING:
			//If down button pressed together with up button or up button pressed when down button has pressed already then go both button pressed.
			//This is for safety for what we try to do. Because if microprocessor catch down first while we want to push both buttons, we can not catch both
			//buttons state.
			if(BUTTONS_Params.UpButton.IsButtonPressed){
				BUTTONS_Result.ButtonsState = BUTTONS_STATE_BOTH_BUTTON_PUSHING;
				//Zero every timers and let buttons timers fresh start for new event.
				BUTTONS_Params.DownButton.ButtonTimer = 0;
				BUTTONS_Params.UpButton.ButtonTimer = 0;
				BUTTONS_Params.ButtonsSystemLocked = false;
				break; // Do not keep this case.
			}
			if(BUTTONS_Params.DownButton.IsButtonPressed){
				if((BUTTONS_Params.DownButton.ButtonTimer >= BUTTON_PRESSED_TIMER_FOR_LED_MODE_HZ_CHANGE) && (LED_Results.LedCurrentMode != LED_STATE_BRIGHTNESS) && (!BUTTONS_Params.ButtonsSystemLocked)){
					if(LED_Results.LedCurrentMode != LED_STATE_IDLE){
						if(LED_Results.LedCurrentMode != LED_STATE_1HZ){
							LED_Results.LedCurrentMode--;
						}
						else{
							LED_Results.LedCurrentMode = LED_STATE_10HZ;
						}
						BUTTONS_Params.DownButton.ButtonTimer = 0;
						BUTTONS_Params.ButtonsSystemLocked = true; //Lock Buttons system can not change Hz mode anymore until user stop pressing
					}
				}
				//Button system lock is unnecessary here so when use push button brightness can decrease continuously.
				if((BUTTONS_Params.DownButton.ButtonTimer >= BUTTON_PRESSED_TIMER_FOR_BRIGHTNESS_CHANGE) && (LED_Results.LedCurrentMode == LED_STATE_BRIGHTNESS)){
					LED_Results.LedBrightness = LED_BRIGHTNESS_DECREASE;
					BUTTONS_Params.DownButton.ButtonTimer = 0;
				}
			}
			else{
				BUTTONS_Result.ButtonsState = BUTTONS_STATE_IDLE;
				BUTTONS_Params.DownButton.ButtonTimer = 0;
			}
			BUTTONS_Params.UpButton.ButtonTimer = 0;
			break;
		case BUTTONS_STATE_BOTH_BUTTON_PUSHING:
			//This approach is different. Sendng message option takes 3 seconds mode changing 1 second. I want to decide system after any button is 0 while system is not locked.
			if((!BUTTONS_Params.DownButton.IsButtonPressed || !BUTTONS_Params.UpButton.IsButtonPressed) && !BUTTONS_Params.ButtonsSystemLocked){
				if(BUTTON_BOTH_PRESSED_MORE_THAN_3_SECS){
					MONITORING_Result.ReadyToSendMonitor = true;
					BUTTONS_Params.DownButton.ButtonTimer = 0;
					BUTTONS_Params.UpButton.ButtonTimer = 0;
					BUTTONS_Params.ButtonsSystemLocked = true;
				}
				else if(BUTTON_BOTH_PRESSED_MORE_THAN_1_LESS_THAN_3_SECS){
					if(LED_Results.LedCurrentMode == LED_STATE_IDLE){
						LED_Results.LedCurrentMode = LED_STATE_1HZ; //Open Led system. Always work firstly blinking mode never work brightness firstly.
					}
					else{
						if(LED_Results.LedCurrentMode != LED_STATE_BRIGHTNESS){
							LED_Results.LedCurrentMode = LED_STATE_BRIGHTNESS;
							//To fix Led before entering Brightness state in LED_Executer.
							LED_Results.NewEnteredBrightnessMode = true;
							BUTTONS_Params.DownButton.ButtonTimer = 0;
							BUTTONS_Params.UpButton.ButtonTimer = 0;
						}
						else{
							LED_Results.LedCurrentMode = LED_STATE_1HZ;
							BUTTONS_Params.DownButton.ButtonTimer = 0;
							BUTTONS_Params.UpButton.ButtonTimer = 0;
						}
					}
					BUTTONS_Params.ButtonsSystemLocked = true;
				}
				//If user keep pushing one button but not pushing other button or not pushing both.
				if(BUTTONS_Params.DownButton.IsButtonPressed && !BUTTONS_Params.UpButton.IsButtonPressed){
					BUTTONS_Result.ButtonsState = BUTTONS_STATE_DOWN_BUTTON_PUSHING;
					BUTTONS_Params.UpButton.ButtonTimer = 0;
				}
				else if(!BUTTONS_Params.DownButton.IsButtonPressed && BUTTONS_Params.UpButton.IsButtonPressed){
					BUTTONS_Result.ButtonsState = BUTTONS_STATE_UP_BUTTON_PUSHING;
					BUTTONS_Params.DownButton.ButtonTimer = 0;
				}
				else if(!BUTTONS_Params.DownButton.IsButtonPressed && !BUTTONS_Params.UpButton.IsButtonPressed){
					BUTTONS_Result.ButtonsState = BUTTONS_STATE_IDLE;
				}
				else{
					BUTTONS_Result.ButtonsState = BUTTONS_STATE_BOTH_BUTTON_PUSHING;
				}
			}
			break;
		default:
			break;
	}
}

