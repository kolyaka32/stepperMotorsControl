#pragma once

#include "main.h"

// Sensor, checking, if reach end from one side
typedef struct {
	uint16_t pin;
	GPIO_TypeDef* port;
} Sensor;

int sensorIsPulled(const Sensor* sensor);
