#ifndef __DIGITALIO_H__
#define __DIGITALIO_H__

#include <Libraries.h>
#include "gpio.h"

typedef enum teDIGITALIO_Polarities{
	DIGITAL_IO_ACTIVE_HIGH,
	DIGITAL_IO_ACTIVE_LOW,
}eDIGITALIO_Polarities;

typedef enum teDIGITALIO_Types{
	DIGITAL_IO_TYPE_INITIALIZE,
	DIGITAL_IO_TYPE_INPUT,
	DIGITAL_IO_TYPE_OUTPUT
}eDIGITALIO_Types;

void DIGITALIO_SetupUnit();
void DIGITALIO_Executer();
bool DIGITALIO_AddIO(GPIO_TypeDef *Port, uint16_t Pin, eDIGITALIO_Types IOType, volatile bool *IOResult);
bool DIGITALIO_RemoveIO(GPIO_TypeDef *Port, uint16_t Pin);

#endif /* __DIGITALIO_H__ */
