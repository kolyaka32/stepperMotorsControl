
#include <stdio.h>
#include <string.h>
#include "task.h"
#include "main.h"


// Variables
Sensor xSensorStart = {.pin = Sensor1_Pin, .port = Sensor1_GPIO_Port};
Sensor xSensorEnd =   {.pin = Sensor2_Pin, .port = Sensor2_GPIO_Port};
Motor xMotor = {.gearboxRatio = 1.0, .substepsCount = 400.0,
	.timHandler = &htim3, .speedDelta = 1, .startSpeed = 10,  // Speed and delta in 0.1 units
	.stopPlus = &xSensorEnd.state, .stopMinus = &xSensorStart.state,
	.pinPul = Motor1Pul_Pin, .portPul = Motor1Pul_GPIO_Port,
	.pinDir = Motor1Dir_Pin, .portDir = Motor1Dir_GPIO_Port,
	.pinEna = Motor1Ena_Pin, .portEna = Motor1Ena_GPIO_Port};
Sensor ySensorStart = {.pin = Sensor3_Pin, .port = Sensor3_GPIO_Port};
Sensor ySensorEnd =   {.pin = Sensor4_Pin, .port = Sensor4_GPIO_Port};
Motor yMotor = {.gearboxRatio = 1.0, .substepsCount = 400.0,
	.timHandler = &htim2, .speedDelta = 1, .startSpeed = 10,  // Speed and delta in 0.1 units
	.stopPlus = &ySensorEnd.state, .stopMinus = &ySensorStart.state,
	.pinPul = Motor2Pul_Pin, .portPul = Motor2Pul_GPIO_Port,
	.pinDir = Motor2Dir_Pin, .portDir = Motor2Dir_GPIO_Port,
	.pinEna = Motor2Ena_Pin, .portEna = Motor2Ena_GPIO_Port};
Sensor unusedSensor = {.pin = Sensor5_Pin, .port = Sensor5_GPIO_Port};
int state = None;


void init() {
	// Resetting
	motorReset(&xMotor);
	motorReset(&yMotor);

	// Set, that calibration required
	//state = RequireCalibration;
	state = Working;
	//motorSetMovePlus(&xMotor, 1);
}

void loop() {
	// Data from USB already getting by interuptions

	// Check sensors
	if (sensorIsPulled(&xSensorStart)) {
		motorReachStart(&xMotor);
		sendUSBsensor();
	}
	if (sensorIsPulled(&xSensorEnd)) {
		motorReachEnd(&xMotor);
		sendUSBsensor();
	}
	if (sensorIsPulled(&ySensorStart)) {
		motorReachStart(&yMotor);
		sendUSBsensor();
	}
	if (sensorIsPulled(&ySensorEnd)) {
		motorReachEnd(&yMotor);
		sendUSBsensor();
	}


	// Movement of motors
	// Asynchronos - by PWM and interuptions
	//motorCheckStep(&xMotor);
	//motorCheckStep(&yMotor);


	// Send USB data
	sendUSBstate();

	// Blinking of first led
	static uint8_t led = 1;
	HAL_GPIO_WritePin(LD1_GPIO_Port, LD1_Pin, led);
	led ^= 1;

	// Sleeping
	HAL_Delay(10);
}
