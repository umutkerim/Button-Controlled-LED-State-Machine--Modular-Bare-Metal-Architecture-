#include <Digital_IO.h>

typedef struct tsDIGITALIO_Slot{
	GPIO_TypeDef* DigitalIOPort;
	uint16_t DigitalIOPin;
	eDIGITALIO_Types IOType;
	volatile bool *IOResult;
	bool LastValue; //This bool is hadrdware friendly especially for output types. It will block software going to WritePin function per loop.
}sDIGITALIO_Slot;

#define DIGITAL_IO_MAX_COUNT						4 //User only has to change here to increase or decrease number of total digital IO.

struct sDIGITALIO_Params{
	sDIGITALIO_Slot DigitalIOSlots[DIGITAL_IO_MAX_COUNT]; //To increase number of max count, check header file named as eDIGITALIO_Name enum.
}DIGITALIO_Params;

void DIGITALIO_SetupUnit()
{
	memset(&DIGITALIO_Params, 0, sizeof(DIGITALIO_Params));
}

void DIGITALIO_Executer()
{
	for(int i = 0; i < DIGITAL_IO_MAX_COUNT; i++){
		if(DIGITALIO_Params.DigitalIOSlots[i].DigitalIOPort == NULL){
			continue;
		}

		if(DIGITALIO_Params.DigitalIOSlots[i].IOType == DIGITAL_IO_TYPE_INPUT){
			*(DIGITALIO_Params.DigitalIOSlots[i].IOResult) = (bool)HAL_GPIO_ReadPin(DIGITALIO_Params.DigitalIOSlots[i].DigitalIOPort, DIGITALIO_Params.DigitalIOSlots[i].DigitalIOPin);
		}
		else{
			// Do not write the same value again to avoid unnecessary CPU load.
			if(DIGITALIO_Params.DigitalIOSlots[i].LastValue != *(DIGITALIO_Params.DigitalIOSlots[i].IOResult)){
				HAL_GPIO_WritePin(DIGITALIO_Params.DigitalIOSlots[i].DigitalIOPort,
								  DIGITALIO_Params.DigitalIOSlots[i].DigitalIOPin,
								  *(DIGITALIO_Params.DigitalIOSlots[i].IOResult) ? GPIO_PIN_SET : GPIO_PIN_RESET);
				DIGITALIO_Params.DigitalIOSlots[i].LastValue = *(DIGITALIO_Params.DigitalIOSlots[i].IOResult);
			}
		}
	}
}

bool DIGITALIO_AddIO(GPIO_TypeDef *Port, uint16_t Pin, eDIGITALIO_Types IOType, volatile bool *IOResult)
{
	if(Port == NULL || IOResult == NULL){
		return false;
	}

	for(int i = 0; i < DIGITAL_IO_MAX_COUNT; i++){
		if(DIGITALIO_Params.DigitalIOSlots[i].DigitalIOPort == NULL){
			DIGITALIO_Params.DigitalIOSlots[i].DigitalIOPort = Port;
			DIGITALIO_Params.DigitalIOSlots[i].DigitalIOPin = Pin;
			DIGITALIO_Params.DigitalIOSlots[i].IOType = IOType;
			DIGITALIO_Params.DigitalIOSlots[i].IOResult = IOResult;
			DIGITALIO_Params.DigitalIOSlots[i].LastValue = false;
			return true;
		}
	}
	return false;
}

bool DIGITALIO_RemoveIO(GPIO_TypeDef *Port, uint16_t Pin)
{
	if(Port == NULL){
		return false;
	}

	for(int i = 0; i < DIGITAL_IO_MAX_COUNT; i++){
		if(DIGITALIO_Params.DigitalIOSlots[i].DigitalIOPort == Port && DIGITALIO_Params.DigitalIOSlots[i].DigitalIOPin == Pin){
			memset(&DIGITALIO_Params.DigitalIOSlots[i], 0, sizeof(sDIGITALIO_Slot));
			return true;
		}
	}
	return false;
}
