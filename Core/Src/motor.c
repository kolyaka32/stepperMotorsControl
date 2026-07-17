#include "motor.h"


void motorReset(Motor* _motor) {
	// Enabling the driver
	HAL_GPIO_WritePin(_motor->portEna, _motor->pinEna, 1);
	// Resetting direction
	HAL_GPIO_WritePin(_motor->portDir, _motor->pinDir, 1);
	HAL_GPIO_WritePin(_motor->portPul, _motor->pinPul, 1);
	// Resetting values
	_motor->currentPos = 0; // Not known
	_motor->targetPos = 0;  // Not moving anywhere
	//_motor->delta = 1;      // Will move at next tick
	_motor->direction = 1;  // Will move in positive direction
	// Allows move left and right
	_motor->stopPlus = 1;
	_motor->stopMinus = 1;
}

void motorSetMovePlus(Motor* _motor, int _value) {
	// Check, if can move here
	if (_motor->stopPlus == 1) {
		// Reset stops
		_motor->stopMinus = 1;
		// Create new target pos
		_motor->targetPos = _motor->currentPos;
		_motor->targetPos += _value * 4.0 * _motor->substepsCount / _motor->gearboxRatio;
		// Set direction - straight
		_motor->direction = 1;
		HAL_GPIO_WritePin(_motor->portDir, _motor->pinDir, 0);
		// Starting movement
		HAL_TIM_Base_Start_IT(_motor->timHandler);
	}
}

void motorSetMoveMinus(Motor* _motor, int _value) {
	// Check, if can move here
	if (_motor->stopMinus == 1) {
		// Reset stops
		_motor->stopPlus = 1;
		// Create new target pos
		_motor->targetPos = _motor->currentPos;
		_motor->targetPos -= _value * 4.0 * _motor->substepsCount / _motor->gearboxRatio;
		// Set direction - opposite
		_motor->direction = -1;
		HAL_GPIO_WritePin(_motor->portDir, _motor->pinDir, 1);
		// Starting movement
		HAL_TIM_Base_Start_IT(_motor->timHandler);
	}
}

/*void motorSetTarget(Motor* _motor, float _target) {
	_motor->targetPos = _motor->length * _target;
	// Check direction
	if (_motor->targetPos > _motor->currentPos) {
		if (_motor->stops & 0b10) {
			_motor->direction = 1;
			HAL_GPIO_WritePin(_motor->portDir, _motor->pinDir, 0);
			// Setting timer
			_motor->nextPul = HAL_GetTick() + _motor->delta;
		}
	} else {
		if (_motor->stops & 0b01) {
			_motor->direction = -1;
			HAL_GPIO_WritePin(_motor->portDir, _motor->pinDir, 1);
			// Setting timer
			_motor->nextPul = HAL_GetTick() + _motor->delta;
		}
	}
}*/

void motorSetSpeed(Motor* _motor, int _speed) {
	// Source freq - 72 MGz
	// Current divider - period by 1000 - 2 toggles per step - substeps - steps - reductor - linear actuator
	//int ratio = 2.0 * _motor->substepsCount / 72000.0 / (float)_speed / _motor->gearboxRatio;

	// Check for max speed
	/*if (ratio < 40) {
		ratio = 40;
	}*/

	int ratio = _speed;

	// Required to set ratio - 1 for correct functioning
	_motor->timHandler->Instance->PSC = ratio - 1;
}

void motorSetStop(Motor* _motor) {
	HAL_TIM_Base_Stop_IT(_motor->timHandler);
}

void motorCheckStep(Motor* _motor) {
	// Check, if at target
	if (_motor->currentPos == _motor->targetPos) {
		// Stop moving
		HAL_TIM_Base_Stop_IT(_motor->timHandler);
	} else {
		// Move
		HAL_GPIO_TogglePin(_motor->portPul, _motor->pinPul);
		// Changing position
		_motor->currentPos += _motor->direction;
	}
}

int motorIsFinish(const Motor* _motor) {
	return _motor->currentPos == _motor->targetPos;
}

int motorGetPosition(const Motor* _motor) {
	return (float)_motor->currentPos * _motor->gearboxRatio / _motor->substepsCount / 4.0;
}

void motorReachStart(Motor* _motor) {
	// Stop moving
	motorSetStop(_motor);
	// Disabling going plus
	_motor->stopMinus = 0;
	// Resetting position
	_motor->currentPos = 0;
	_motor->targetPos = 0;
}

void motorReachEnd(Motor* _motor) {
	// Stop moving
	motorSetStop(_motor);
	// Disabling going minus
	_motor->stopPlus = 0;
}
