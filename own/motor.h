#pragma once

#include "main.h"

typedef uint32_t timer;

typedef struct {
	timer nextPul;   // Time, when required next pull
	timer delta;
	//uint32_t length;      // Number of steps from start to end
	int currentPos;  // Current position get by integration over steps
	int targetPos;   // Target position, where motor try to get
	int8_t direction;  // 1 for going + and -1 for going left
	uint8_t stops;     // Bits showing allowance move left (1 bit) and right (2 bit)
	// Pins
	uint16_t pinPul;
	GPIO_TypeDef* portPul;
	uint16_t pinDir;
	GPIO_TypeDef* portDir;
	uint16_t pinEna;
	GPIO_TypeDef* portEna;
} Motor;

void motorReset(Motor* motor);
// Commands from upper level
void motorSetTarget(Motor* motor, float target);
void motorSetSpeed(Motor* motor, float speed);
void motorStop(Motor* motor);
void motorContinue(Motor* motor);
// Every cycle update
void motorCheckStep(Motor* motor);
int  motorGetState(const Motor* motor);
int  motorIsFinish(const Motor* motor);
// Interaction with sensors
void motorReachStart(Motor* motor);
void motorReachEnd(Motor* motor);
