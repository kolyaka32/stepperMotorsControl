#pragma once

#include "main.h"

// Sensor, checking, if reach end from one side
typedef struct {
	int state;  // Last measure state
	// Connection
	uint16_t pin;
	GPIO_TypeDef* port;
} Sensor;

// Check sensor state, return true, if changed to true
int sensorIsPulled(Sensor* sensor);
