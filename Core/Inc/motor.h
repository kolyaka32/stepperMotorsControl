#pragma once

#include "main.h"


typedef uint32_t timer;

typedef struct {
	// Current movement
	int currentPos;     // Current position, in substeps
	int targetPos;      // Target position where motor try to get, in substeps
	int8_t direction;   // +1 for going plus and -1 for going minus
	uint8_t stopPlus;   // Bit showing allowance move left  // ! Check correction - as 2 bits
	uint8_t stopMinus;  // Bit showing allowance move right
	// Gear ratios
	const float gearboxRatio;   // mm in one step of motor
	const float substepsCount;  // Count of substeps in step
	float freqMult;             // Multiplier for timer ARR calculation
	// Speed control
	unsigned speedCount;   // Counter for change speed (for acceleration/deacceleration)
	float targetSpeed;       // ARR in timer, set at full speed (already with -1)
	const float startSpeed;  // ARR in timer, set at start (already with -1)
	const int speedDelta;  // Number of steps required to accelerate by 1
	const int stopARR;     // ARR in timer, set at full stop
	unsigned stopCount;    // Count, after which motor start stopping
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
