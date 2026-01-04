#include <Callbacks.h>


typedef struct tsCALLBACKS_Slot{
	tvCALLBACK_Function Function;
	uintptr_t Source; //Source adress
	uintptr_t Destination; //Destination adress;
	bool IsThisSlotUsing;
}sCALLBACKS_Slot;

//For this baremetal project, I challenged myself not using dynamic memory for all static memories I have to define this in same logic.
#define CALLBACKS_TIMER_CALLBACK_COUNT								3 // 2 Buttons + 1 Led = 3 Timers active in this project.
#define CALLBACKS_UART_CHANNEL_CALLBACK_COUNT						1 // 1 UART Channel is active in this project.

typedef struct tsCALLBACKS_Functions{
	sCALLBACKS_Slot System1msTickFunction[CALLBACKS_TIMER_CALLBACK_COUNT];
	sCALLBACKS_Slot UARTTxCompletedFunction[CALLBACKS_UART_CHANNEL_CALLBACK_COUNT];
	sCALLBACKS_Slot UARTRxCompletedFunction[CALLBACKS_UART_CHANNEL_CALLBACK_COUNT]; //It can be activated in other projects.
	sCALLBACKS_Slot UARTErrorFunction[CALLBACKS_UART_CHANNEL_CALLBACK_COUNT];
}sCALLBACKS_Functions;

sCALLBACKS_Functions CALLBACK_Functions;

//STM32, HAL Library Tick counter, increases per ms.
extern volatile uint32_t uwTick;

static bool CALLBACKS_PrepareCallbackFunctionSlot(uintptr_t Source, uintptr_t Destination, tvCALLBACK_Function UserNamedCallbackFunction, sCALLBACKS_Slot *CallbackFunctionSlot, uint8_t TotalSlotCount);
static bool CALLBACKS_EmptyCallbackFunctionSlot(uintptr_t Source, uintptr_t Destination, tvCALLBACK_Function UserNamedCallbackFunction, sCALLBACKS_Slot *CallbackFunctionSlot, uint8_t TotalSlotCount);

void CALLBACKS_SetupUnit(void)
{
	memset(&CALLBACK_Functions, 0, sizeof(CALLBACK_Functions));
}

void CALLBACKS_Executer(void)
{
	//Nothing to do here.
}

bool CALLBACKS_AddCallbackFunction(uintptr_t Source, uintptr_t Destination, eCALLBACKS_Types CallbackType, tvCALLBACK_Function UserNamedCallbackFunction)
{
	switch(CallbackType){
		case CALLBACKS_TYPE_1MS_SYSTICK_CALLBACK:
			return CALLBACKS_PrepareCallbackFunctionSlot(Source, Destination, UserNamedCallbackFunction, CALLBACK_Functions.System1msTickFunction, CALLBACKS_TIMER_CALLBACK_COUNT);
		case CALLBACKS_TYPE_UART_TX_CPLT_CALLBACK:
			return CALLBACKS_PrepareCallbackFunctionSlot(Source, Destination, UserNamedCallbackFunction, CALLBACK_Functions.UARTTxCompletedFunction, CALLBACKS_UART_CHANNEL_CALLBACK_COUNT);
		case CALLBACKS_TYPE_UART_RX_CPLT_CALLBACK:
			return CALLBACKS_PrepareCallbackFunctionSlot(Source, Destination, UserNamedCallbackFunction, CALLBACK_Functions.UARTRxCompletedFunction, CALLBACKS_UART_CHANNEL_CALLBACK_COUNT);
		case CALLBACKS_TYPE_UART_ERROR_CALLBACK:
			return CALLBACKS_PrepareCallbackFunctionSlot(Source, Destination, UserNamedCallbackFunction, CALLBACK_Functions.UARTErrorFunction, CALLBACKS_UART_CHANNEL_CALLBACK_COUNT);
		default:
			return false;
	}
}

bool CALLBACKS_DeleteCallbackFuntion(uintptr_t Source, uintptr_t Destination, eCALLBACKS_Types CallbackType, tvCALLBACK_Function UserNamedCallbackFunction)
{
	switch(CallbackType){
		case CALLBACKS_TYPE_1MS_SYSTICK_CALLBACK:
			return CALLBACKS_EmptyCallbackFunctionSlot(Source, Destination, UserNamedCallbackFunction, CALLBACK_Functions.System1msTickFunction, CALLBACKS_TIMER_CALLBACK_COUNT);
		case CALLBACKS_TYPE_UART_TX_CPLT_CALLBACK:
			return CALLBACKS_EmptyCallbackFunctionSlot(Source, Destination, UserNamedCallbackFunction, CALLBACK_Functions.UARTTxCompletedFunction, CALLBACKS_UART_CHANNEL_CALLBACK_COUNT);
		case CALLBACKS_TYPE_UART_RX_CPLT_CALLBACK:
			return CALLBACKS_EmptyCallbackFunctionSlot(Source, Destination, UserNamedCallbackFunction, CALLBACK_Functions.UARTRxCompletedFunction, CALLBACKS_UART_CHANNEL_CALLBACK_COUNT);
		case CALLBACKS_TYPE_UART_ERROR_CALLBACK:
			return CALLBACKS_EmptyCallbackFunctionSlot(Source, Destination, UserNamedCallbackFunction, CALLBACK_Functions.UARTErrorFunction, CALLBACKS_UART_CHANNEL_CALLBACK_COUNT);
		default:
			return false;
	}
}

static bool CALLBACKS_PrepareCallbackFunctionSlot(uintptr_t Source, uintptr_t Destination, tvCALLBACK_Function UserNamedCallbackFunction, sCALLBACKS_Slot *CallbackFunctionSlot, uint8_t TotalSlotCount)
{

	for(int i = 0; i < TotalSlotCount; i++){
		//Find empty slot and fill it.
		if(CallbackFunctionSlot[i].IsThisSlotUsing == false){
			CallbackFunctionSlot[i].Source = Source;
			CallbackFunctionSlot[i].Destination = Destination;
			CallbackFunctionSlot[i].Function = UserNamedCallbackFunction;
			CallbackFunctionSlot[i].IsThisSlotUsing = true;

			return true;
		}
	}
	//If there is no slot then return false.
	return false;
}

static bool CALLBACKS_EmptyCallbackFunctionSlot(uintptr_t Source, uintptr_t Destination, tvCALLBACK_Function UserNamedCallbackFunction, sCALLBACKS_Slot *CallbackFunctionSlot, uint8_t TotalSlotCount)
{
	for(int i = 0; i < TotalSlotCount; i++){
		if((CallbackFunctionSlot[i].IsThisSlotUsing == true) &&
		   (CallbackFunctionSlot[i].Source == Source) &&
		   (CallbackFunctionSlot[i].Function == UserNamedCallbackFunction)){
			CallbackFunctionSlot[i].Source = 0U;
			CallbackFunctionSlot[i].Destination = 0U;
			CallbackFunctionSlot[i].Function = NULL;
			CallbackFunctionSlot[i].IsThisSlotUsing = false;

			return true;
		}
	}
	return false;
}

void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart)
{
	for(int i = 0; i < CALLBACKS_UART_CHANNEL_CALLBACK_COUNT; i++){
		if(CALLBACK_Functions.UARTTxCompletedFunction[i].IsThisSlotUsing && CALLBACK_Functions.UARTTxCompletedFunction[i].Source == (uintptr_t)huart){
			CALLBACK_Functions.UARTTxCompletedFunction[i].Function(CALLBACK_Functions.UARTTxCompletedFunction[i].Source, CALLBACK_Functions.UARTTxCompletedFunction[i].Destination, CALLBACKS_TYPE_UART_TX_CPLT_CALLBACK);
		}
	}
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
	for(int i = 0; i < CALLBACKS_UART_CHANNEL_CALLBACK_COUNT; i++){
		if(CALLBACK_Functions.UARTRxCompletedFunction[i].IsThisSlotUsing && CALLBACK_Functions.UARTRxCompletedFunction[i].Source == (uintptr_t)huart){
			CALLBACK_Functions.UARTRxCompletedFunction[i].Function(CALLBACK_Functions.UARTRxCompletedFunction[i].Source, CALLBACK_Functions.UARTRxCompletedFunction[i].Destination, CALLBACKS_TYPE_UART_RX_CPLT_CALLBACK);
		}
	}
}

void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart)
{
	for(int i = 0; i < CALLBACKS_UART_CHANNEL_CALLBACK_COUNT; i++){
		if(CALLBACK_Functions.UARTErrorFunction[i].IsThisSlotUsing && CALLBACK_Functions.UARTErrorFunction[i].Source == (uintptr_t)huart){
			CALLBACK_Functions.UARTErrorFunction[i].Function(CALLBACK_Functions.UARTErrorFunction[i].Source, CALLBACK_Functions.UARTErrorFunction[i].Destination, CALLBACKS_TYPE_UART_RX_CPLT_CALLBACK);
		}
	}
}

void HAL_IncTick(void)
{
	uwTick++;
	for(int i = 0; i < CALLBACKS_TIMER_CALLBACK_COUNT ;i++){
		if(CALLBACK_Functions.System1msTickFunction[i].IsThisSlotUsing == true){
			CALLBACK_Functions.System1msTickFunction[i].Function(CALLBACK_Functions.System1msTickFunction[i].Source,
																 CALLBACK_Functions.System1msTickFunction[i].Destination,
																 CALLBACKS_TYPE_1MS_SYSTICK_CALLBACK);
		}
	}
}
