#include "motor.h"


void motorReset(Motor* _motor) {
	// Enabling the driver
	HAL_GPIO_WritePin(_motor->portEna, _motor->pinEna, 1);
	HAL_GPIO_WritePin(_motor->portPul, _motor->pinPul, 1);
	HAL_GPIO_WritePin(_motor->portDir, _motor->pinDir, 1);
	// Resetting values
	_motor->currentPos = 0;
	_motor->targetPos = 0;  // Not moving anywhere
	_motor->delta = 0;      // Will be at next tick
	_motor->length = -1;    // Not known
	_motor->nextPul = -1;   // Much of time
	_motor->direction = 1;  // Will move in positive direction
	_motor->stops = 0b11;   // Allows move left and right
}

void motorSetTarget(Motor* _motor, float _target) {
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
}

void motorSetSpeed(Motor* _motor, float _speed) {
	_motor->delta = 0;  // ! required calculate from speed
}

void motorStop(Motor* _motor) {
	_motor->nextPul = -1;  // Much of time, never happen
	// Setting stop
	_motor->stops = 0b00;
}

void motorContinue(Motor* _motor) {
	_motor->nextPul = HAL_GetTick() + _motor->delta;
	// resetting stop
	_motor->stops = 0b11;
}

void motorCheckStep(Motor* _motor) {
	if (HAL_GetTick() > _motor->nextPul) {
		// Applying pull
		//HAL_GPIO_WritePin(GPIOB, _motor->pinPul, state);
		HAL_GPIO_TogglePin(_motor->portPul, _motor->pinPul);
		// Changing position
		if (_motor->direction > 0) {
			_motor->currentPos++;
		} else {
			_motor->currentPos--;
		}
		// Check, if at target
		if (_motor->currentPos == _motor->targetPos) {
			// stop moving
			_motor->nextPul = -1;
		} else {
			// Updating time
			_motor->nextPul = HAL_GetTick() + _motor->delta;
		}
	}
}

int motorGetState(const Motor* _motor) {
	return 0;  // ! Ask, if required
}

int motorIsFinish(const Motor* _motor) {
	return _motor->currentPos == _motor->targetPos;
}

void motorReachStart(Motor* _motor) {
	// Check, if need to stop
	if (_motor->direction < 0) {
		_motor->direction = 1;
		_motor->nextPul = -1;
	}
	// Set flag to disable going left
	_motor->stops &= 0b10;
	// Resetting position
	if (_motor->length < 0) {
		_motor->currentPos = 0;
	}
}

void motorReachEnd(Motor* _motor) {
	// Check, if need to stop
	if (_motor->direction > 0) {
		_motor->direction = -1;
		_motor->nextPul = -1;
	}
	// Set flag to disable going right
	_motor->stops &= 0b01;
	// Setting new length
	if (_motor->length < 0) {
		_motor->length = _motor->currentPos;
	}
}
