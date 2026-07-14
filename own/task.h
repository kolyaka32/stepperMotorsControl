#pragma once

#include "USB.h"
#include "sensor.h"
#include "motor.h"


// Posible system state
enum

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
