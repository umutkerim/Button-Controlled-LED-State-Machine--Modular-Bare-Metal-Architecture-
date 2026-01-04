#include "Project.h"
//Include all core header files;
#include "main.h"
#include "tim.h"
#include "gpio.h"
#include "usart.h"

#include "Callbacks.h"
#include "TimerRegister.h"
#include "Digital_IO.h"
#include "LED.h"
#include "Monitoring.h"


void PROJECT_SetupUnit()
{
	CALLBACKS_SetupUnit();
	DIGITALIO_SetupUnit();
	TimerRegister_SetupUnit();

	BRIGHTNESS_SetupUnit(&htim3, TIM_CHANNEL_1);
	MONITORING_SetupUnit();
	LED_SetupUnit();
	BUTTON_SetupUnit();
}

void PROJECT_Executer()
{
	CALLBACKS_Executer();
	DIGITALIO_Executer();
	TimerRegister_Executer();

	BRIGHTNESS_Executer();
	MONITORING_Executer();
	LED_Executer();
	BUTTON_Executer();
}
