#ifndef __CALLBACKS_H__
#define __CALLBACKS_H__

#include <Libraries.h>

typedef enum teCALLBACKS_Types{
	//Timer Callback
    CALLBACKS_TYPE_1MS_SYSTICK_CALLBACK,
	//UART Callback types. In this project ONLY TXCPLT and ERROR is going to be used! The rest is for reusability for other projects.
	CALLBACKS_TYPE_UART_TX_CPLT_CALLBACK,
	CALLBACKS_TYPE_UART_RX_CPLT_CALLBACK, // For this project useless, in reusability stays here.
	CALLBACKS_TYPE_UART_ERROR_CALLBACK,
	/*This one counts how many CALLBACKS defined. It will be used for Array, if CALLBACKS library
	 * designed with LinkedList, then below enum CALLBACKS_TYPE_COUNT wouldn't be used. */
    CALLBACKS_TYPE_COUNT
} eCALLBACKS_Types;

//If new Timers added, new enums going to add here.
typedef enum teCALLBACKS_TIMER_CALLBACK{
	CALLBACKS_TIMER_LED_TICK,
	CALLBACKS_TIMER_BUTTON_1_TICK,
	CALLBACKS_TIMER_B


}eCALLBACKS_TIMER_CALLBACK;

typedef void (*tvCALLBACK_Function)(uintptr_t Source, uintptr_t Destination ,eCALLBACKS_Types CallbackType);

bool CALLBACKS_AddCallbackFunction(uintptr_t Source, uintptr_t Destination, eCALLBACKS_Types CallbackType, tvCALLBACK_Function UserNamedCallbackFunction);



#endif /* __CALLBACKS_H__ */
