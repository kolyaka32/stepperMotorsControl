#include "motor.h"


void motorReset(Motor* _motor) {
	// Enabling the driver
	HAL_GPIO_WritePin(_motor->portEna, _motor->pinEna, 1);
	// Resetting direction
	HAL_GPIO_WritePin(_motor->portDir, _motor->pinDir, 1);
	HAL_GPIO_WritePin(_motor->portPul, _motor->pinPul, 0);
	// Resetting values
	_motor->currentPos = 0; // Not known
	_motor->targetPos = 0;  // Not moving anywhere
	//_motor->delta = 1;      // Will move at next tick
	_motor->direction = 1;  // Will move in positive direction
	// Allows move left and right
	_motor->stopPlus = 1;
	_motor->stopMinus = 1;
	// Speeds
	_motor->targetARR = _motor->startARR;
}

void motorSetMovePlus(Motor* _motor, int _value) {
	// Check, if can move here
	if (_motor->stopPlus == 1) {
		// Reset stops
		_motor->stopMinus = 1;
		// Create new target pos
		int offset = _value * 4.0 * _motor->substepsCount / _motor->gearboxRatio;
		_motor->targetPos = _motor->currentPos + offset;
		// Set direction - straight
		_motor->direction = 1;
		HAL_GPIO_WritePin(_motor->portDir, _motor->pinDir, 0);
		// Starting movement
		HAL_TIM_Base_Start_IT(_motor->timHandler);
		// Set speed
		_motor->timHandler->Instance->CNT = 0;
		_motor->timHandler->Instance->ARR = _motor->startARR;
		_motor->speedCount = 0;
		_motor->stopCount = offset - 5000 / _motor->targetARR;
	}
}

void motorSetMoveMinus(Motor* _motor, int _value) {
	// Check, if can move here
	if (_motor->stopMinus == 1) {
		// Reset stops
		_motor->stopPlus = 1;
		// Create new target pos
		int offset = _value * 4.0 * _motor->substepsCount / _motor->gearboxRatio;
		_motor->targetPos = _motor->currentPos - offset;
		// Set direction - opposite
		_motor->direction = -1;
		HAL_GPIO_WritePin(_motor->portDir, _motor->pinDir, 1);
		// Starting movement
		HAL_TIM_Base_Start_IT(_motor->timHandler);
		// Set speed
		_motor->timHandler->Instance->CNT = 0;
		_motor->timHandler->Instance->ARR = _motor->startARR;
		_motor->speedCount = 0;
		_motor->stopCount = offset - 5000 / _motor->targetARR;
	}
}

void motorSetMovePlusDir(Motor* _motor) {
	// Check, if can move here
	if (_motor->stopPlus == 1) {
		// Reset stops
		_motor->stopMinus = 1;
		// Create new target pos
		_motor->targetPos = _motor->currentPos - 1;
		// Set direction - straight
		_motor->direction = 1;
		HAL_GPIO_WritePin(_motor->portDir, _motor->pinDir, 0);
		// Starting movement
		HAL_TIM_Base_Start_IT(_motor->timHandler);
		// Set speed
		_motor->timHandler->Instance->CNT = 0;
		_motor->timHandler->Instance->ARR = _motor->startARR;
		_motor->speedCount = 0;
		_motor->stopCount = -1;
	}
}

void motorSetMoveMinusDir(Motor* _motor) {
	// Check, if can move here
	if (_motor->stopMinus == 1) {
		// Reset stops
		_motor->stopPlus = 1;
		// Create new target pos
		_motor->targetPos = _motor->currentPos + 1;
		// Set direction - opposite
		_motor->direction = -1;
		HAL_GPIO_WritePin(_motor->portDir, _motor->pinDir, 1);
		// Starting movement
		HAL_TIM_Base_Start_IT(_motor->timHandler);
		// Set speed
		_motor->timHandler->Instance->CNT = 0;
		_motor->timHandler->Instance->ARR = _motor->startARR;
		_motor->speedCount = 0;
		_motor->stopCount = -1;
	}
}

void motorSetSpeed(Motor* _motor, int _speed) {
	// Source freq - 50 kGz
	int ratio = 50000.0 / _motor->substepsCount / (float)_speed / _motor->gearboxRatio;
	_motor->targetARR = ratio - 1;
	// Check, if more then start
	if (_motor->targetARR > _motor->startARR) {
		_motor->targetARR = _motor->startARR;
	}
}

void motorSetStop(Motor* _motor) {
	HAL_TIM_Base_Stop_IT(_motor->timHandler);
}

void motorCheckStep(Motor* _motor) {
	// Check, if at target
	if (_motor->currentPos == _motor->targetPos) {
		// Stop moving
		HAL_TIM_Base_Stop_IT(_motor->timHandler);
		return;
	}
	// Move
	HAL_GPIO_TogglePin(_motor->portPul, _motor->pinPul);
	// Changing position
	_motor->currentPos += _motor->direction;
	// Update speed
	_motor->speedCount++;
	// Check stop
	if (_motor->speedCount > _motor->stopCount) {
		_motor->timHandler->Instance->ARR++;
		return;
	}
	// Accelerating every speedDelta steps
	if (_motor->speedCount % _motor->speedDelta == 0) {
		if (_motor->timHandler->Instance->ARR > _motor->targetARR) {
			_motor->timHandler->Instance->ARR--;
			return;
		}
		if (_motor->timHandler->Instance->ARR < _motor->targetARR) {
			_motor->timHandler->Instance->ARR++;
			return;
		}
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
