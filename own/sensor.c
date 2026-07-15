#include "sensor.h"
#include "USB.h"


int sensorIsPulled(Sensor* _sensor) {
	// Saving previous state
	int lastState = _sensor->state;
	// Getting new
	_sensor->state = HAL_GPIO_ReadPin(_sensor->port, _sensor->pin);
	return (lastState == 0) && (_sensor->state == 1);
}
