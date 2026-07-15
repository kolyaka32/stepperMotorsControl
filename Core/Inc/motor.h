#pragma once

#include "main.h"

extern TIM_HandleTypeDef htim3;

typedef uint32_t timer;

typedef struct {
	timer nextPul;      // Time, when required next pull
	timer delta;        // Calculated time between pulses for setted speed
	int currentPos;     // Current position, in substeps
	int targetPos;      // Target position where motor try to get, in substeps
	int8_t direction;   // +1 for going plus and -1 for going minus
	uint8_t stopPlus;   // Bit showing allowance move left  // ! Check correction - as 2 bits
	uint8_t stopMinus;  // Bit showing allowance move right
	// Gear ratios
	float gearboxRatio;   // mm in one step of motor
	float substepsCount;  // Count of substeps in step
	// Connection
	uint16_t pinPul;
	GPIO_TypeDef* portPul;
	uint16_t pinDir;
	GPIO_TypeDef* portDir;
	uint16_t pinEna;
	GPIO_TypeDef* portEna;
} Motor;

void motorReset(Motor* motor);
// Commands from upper level
void motorSetMovePlus(Motor* motor, int value);   // Set movement in plus direction in mm
void motorSetMoveMinus(Motor* motor, int value);  // Set movement in minus direction in mm
void motorSetSpeed(Motor* motor, int speed);      // Set speed in mm/s
void motorSetStop(Motor* motor);  // Stop movement of motors (continued by any other set command)
// Every cycle update
void motorCheckStep(Motor* motor);
int  motorIsFinish(const Motor* motor);
int  motorGetPosition(const Motor* motor);  // Return current position, in mm
// Interaction with sensors
void motorReachStart(Motor* motor);
void motorReachEnd(Motor* motor);
