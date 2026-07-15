#pragma once

#include "USB.h"
#include "sensor.h"
#include "motor.h"


// Possible system state
enum States {
	None,
	Alarm,
	RequireCalibration,
	Calibration,
	Working,
	Stopped,
};

// Active parts
extern Motor xMotor;
extern Sensor xSensorStart,xSensorEnd;
extern Motor yMotor;
extern Sensor ySensorStart,ySensorEnd;
extern int state;

// Function runs once before after initialisation before start
void init();

// Function runs every cycle
void loop();
