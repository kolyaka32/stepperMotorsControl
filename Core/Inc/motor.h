#pragma once

#include "main.h"


typedef uint32_t timer;

typedef struct {
	// Current movement
	int currentPos;        // Current position, in substeps
	int targetPos;         // Target position where motor try to get, in substeps
	int8_t direction;      // +1 for going plus and -1 for going minus
	const int* stopPlus;   // Pointer to flag, if could go in plus
	const int* stopMinus;  // Pointer to flag, if could go in minus
	// Gear ratios
	const float gearboxRatio;   // mm in one rotation
	const float substepsCount;  // Count of substeps in step
	int freqMult;               // Multiplier for timer ARR calculation, 0.1 of actual value
	// Speed control
	unsigned speedCount;     // Counter for change speed (for acceleration/deacceleration)
	int currentSpeed;        // Current speed, 0.1 of actual value
	int targetSpeed;         // Speed that be at main part, 0.1 of actual value
	const int startSpeed;    // Speed, from which motor start rotating, 0.1 of actual value
	const int speedDelta;    // How much speed is changing per one step, 0.1 of actual value
	unsigned stopCount;      // Count, after which motor start stopping
	// Connections
	const uint16_t pinPul;
	GPIO_TypeDef* portPul;
	const uint16_t pinDir;
	GPIO_TypeDef* portDir;
	const uint16_t pinEna;
	GPIO_TypeDef* portEna;
	TIM_HandleTypeDef *timHandler;
} Motor;

void motorReset(Motor* motor);
void motorStart(Motor* motor);
// Commands from upper level
void motorSetMovePlus(Motor* motor, int value);   // Set movement in plus direction in mm
void motorSetMoveMinus(Motor* motor, int value);  // Set movement in minus direction in mm
void motorSetMovePlusDir(Motor* motor);   // Set infinite movement in plus direction
void motorSetMoveMinusDir(Motor* motor);  // Set infinite movement in minus direction
void motorSetSpeed(Motor* motor, int speed);      // Set speed in mm/s
void motorSetStop(Motor* motor);  // Stop movement of motors (continued by any other set command)
// Interrupts
void motorCheckStep(Motor* motor);
// Interaction with sensors
void motorReachStart(Motor* motor);
void motorReachEnd(Motor* motor);
// Cycle updates
int  motorIsFinish(const Motor* motor);
int  motorGetPosition(const Motor* motor);  // Return current position, in mm
