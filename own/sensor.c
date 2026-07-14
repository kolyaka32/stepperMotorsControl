#include "sensor.h"
#include "USB.h"


int sensorIsPulled(const Sensor* _sensor) {
	return HAL_GPIO_ReadPin(_sensor->port, _sensor->pin);
}
