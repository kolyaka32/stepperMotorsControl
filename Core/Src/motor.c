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
	_motor->direction = 1;  // Will move in positive direction
	// Allows move left and right
	_motor->stopPlus = 1;
	_motor->stopMinus = 1;
	// Speeds
	_motor->targetSpeed = _motor->startSpeed;
	// 50000 - basic fre, 10 - multiplier for distance
	_motor->freqMult = 50000 * 10 / _motor->gearboxRatio / _motor->substepsCount;
}

void motorSetMovePlus(Motor* _motor, int _value) {
	// Check, if can move here
	if (_motor->stopPlus == 1) {
		// Reset stops
		_motor->stopMinus = 1;
		// Create new target pos
		int offset = _value * 2.0 * _motor->substepsCount * _motor->gearboxRatio;
		_motor->targetPos = _motor->currentPos + offset;
		// Set direction - straight
		_motor->direction = 1;
		HAL_GPIO_WritePin(_motor->portDir, _motor->pinDir, 0);
		// Set speed
		_motor->timHandler->Instance->CNT = 0;
		_motor->currentSpeed = _motor->startSpeed;
		_motor->timHandler->Instance->ARR = _motor->freqMult/_motor->currentSpeed - 1;
		_motor->speedCount = 0;
		_motor->stopCount = offset - _motor->targetSpeed * 10 / _motor->speedDelta;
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
		int offset = _value * 2.0 * _motor->substepsCount * _motor->gearboxRatio;
		_motor->targetPos = _motor->currentPos - offset;
		// Set direction - opposite
		_motor->direction = -1;
		HAL_GPIO_WritePin(_motor->portDir, _motor->pinDir, 1);
		// Set speed
		_motor->timHandler->Instance->CNT = 0;
		_motor->currentSpeed = _motor->startSpeed;
		_motor->timHandler->Instance->ARR = _motor->freqMult/_motor->currentSpeed - 1;
		_motor->speedCount = 0;
		_motor->stopCount = offset - _motor->targetSpeed * 10 / _motor->speedDelta;
		// Starting movement
		HAL_TIM_Base_Start_IT(_motor->timHandler);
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
		// Set speed
		_motor->timHandler->Instance->CNT = 0;
		_motor->currentSpeed = _motor->startSpeed;
		_motor->timHandler->Instance->ARR = _motor->freqMult/_motor->currentSpeed - 1;
		_motor->speedCount = 0;
		_motor->stopCount = -1;
		// Starting movement
		HAL_TIM_Base_Start_IT(_motor->timHandler);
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
		// Set speed
		_motor->timHandler->Instance->CNT = 0;
		_motor->currentSpeed = _motor->startSpeed;
		_motor->timHandler->Instance->ARR = _motor->freqMult/_motor->currentSpeed - 1;
		_motor->speedCount = 0;
		_motor->stopCount = -1;
		// Starting movement
		HAL_TIM_Base_Start_IT(_motor->timHandler);
	}
}

void motorSetSpeed(Motor* _motor, int _speed) {
	_motor->targetSpeed = _speed * 10;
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
		if (_motor->speedCount % 10 == 0) {
			_motor->currentSpeed -= _motor->speedDelta;
			_motor->timHandler->Instance->ARR = _motor->freqMult/_motor->currentSpeed - 1;
			return;
		}
	}
	// Accelerating every 20 steps
	if (_motor->speedCount % 20 == 0) {
		// Check speed increase/decrease
		if (_motor->currentSpeed < _motor->targetSpeed) {
			_motor->currentSpeed += _motor->speedDelta;
			_motor->timHandler->Instance->ARR = _motor->freqMult/_motor->currentSpeed - 1;
			return;
		}
		if (_motor->currentSpeed > _motor->targetSpeed) {
			_motor->currentSpeed -= _motor->speedDelta;
			_motor->timHandler->Instance->ARR = _motor->freqMult/_motor->currentSpeed - 1;
			return;
		}
	}
}

int motorIsFinish(const Motor* _motor) {
	return _motor->currentPos == _motor->targetPos;
}

int motorGetPosition(const Motor* _motor) {
	return (float)_motor->currentPos / _motor->gearboxRatio / _motor->substepsCount / 2.0;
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
