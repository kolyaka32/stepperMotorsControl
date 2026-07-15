#include "motor.h"


void motorReset(Motor* _motor) {
	// Enabling the driver
	HAL_GPIO_WritePin(_motor->portEna, _motor->pinEna, 1);
	//HAL_GPIO_WritePin(_motor->portPul, _motor->pinPul, 1);
	HAL_GPIO_WritePin(_motor->portDir, _motor->pinDir, 1);
	// Resetting values
	_motor->currentPos = 0; // Not known
	_motor->targetPos = 0;  // Not moving anywhere
	_motor->delta = 1;      // Will move at next tick
	_motor->nextPul = -1;   // Much of time - never
	_motor->direction = 1;  // Will move in positive direction
	// Allows move left and right
	_motor->stopPlus = 1;
	_motor->stopMinus = 1;
}

void motorSetMovePlus(Motor* _motor, int _value) {
	// Reset stops
	_motor->stopPlus = 1;
	_motor->stopMinus = 1;
	// Create new target pos
	_motor->targetPos = _motor->currentPos + _value * _motor->substepsCount / _motor->gearboxRatio;
	// Set direction - straight
	_motor->direction = 1;
	HAL_GPIO_WritePin(_motor->portDir, _motor->pinDir, 0);
	// Set next pull - now
	_motor->nextPul = HAL_GetTick();

	HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1);
}

void motorSetMoveMinus(Motor* _motor, int _value) {
	// Reset stops
	_motor->stopPlus = 1;
	_motor->stopMinus = 1;
	// Create new target pos
	_motor->targetPos = _motor->currentPos - _value * _motor->substepsCount / _motor->gearboxRatio;
	// Set direction - opposite
	_motor->direction = -1;
	HAL_GPIO_WritePin(_motor->portDir, _motor->pinDir, 1);
	// Set next pull - now
	_motor->nextPul = HAL_GetTick();

	HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1);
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
	_motor->delta = 1000 * _motor->gearboxRatio / 2 / _speed / _motor->substepsCount;
	//_speed / _motor->gearboxRatio * _motor->substepsCount * 2 / 1000;  // Steps per ms
	// Check, if moving
	/*if (_motor->nextPul != -1) {
		// Set next pull - now
		_motor->nextPul = HAL_GetTick() + _motor->delta;
	}*/
	TIM3->PSC = _speed;
	//TIM3->PSC = 50;
}

void motorSetStop(Motor* _motor) {
	_motor->nextPul = -1;  // Much of time, never happen
	// Setting stop
	_motor->stopPlus = 0;
	_motor->stopMinus = 0;

	HAL_TIM_PWM_Stop(&htim3, TIM_CHANNEL_1);
}

void motorCheckStep(Motor* _motor) {
	if (HAL_GetTick() >= _motor->nextPul) {
		// Applying pull
		//HAL_GPIO_TogglePin(_motor->portPul, _motor->pinPul);
		// Changing position
		if (_motor->direction > 0) {
			_motor->currentPos++;
			_motor->stopMinus = 1;
		} else {
			_motor->currentPos--;
			_motor->stopPlus = 1;
		}
		// Check, if at target
		if (_motor->currentPos == _motor->targetPos) {
			// Stop moving
			_motor->nextPul = -1;
			return;
		}
		// Updating time
		_motor->nextPul = HAL_GetTick() + _motor->delta;
	}
}

int motorIsFinish(const Motor* _motor) {
	return _motor->currentPos == _motor->targetPos;
}

int motorGetPosition(const Motor* _motor) {
	return (float)_motor->currentPos * _motor->gearboxRatio / _motor->substepsCount;
}

void motorReachStart(Motor* _motor) {
	// Stop moving
	_motor->nextPul = -1;
	// Disabling going plus
	_motor->stopMinus = 0;
	// Resetting position
	_motor->currentPos = 0;
	_motor->targetPos = 0;
}

void motorReachEnd(Motor* _motor) {
	// Stop moving
	_motor->nextPul = -1;
	// Disabling going minus
	_motor->stopPlus = 0;
}
