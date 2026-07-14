
#include <stdio.h>
#include <string.h>
#include "task.h"
#include "main.h"


// Variables
// Active parts
Motor xMotor = {.pinPul = Motor1Pul_Pin, .portPul = Motor1Pul_GPIO_Port, .pinDir = Motor1Dir_Pin,
	.portDir = Motor1Dir_GPIO_Port, .pinEna = Motor1Ena_Pin, .portEna = Motor1Ena_GPIO_Port};
Sensor xSensorStart = {.pin = Sensor1_Pin, .port = Sensor1_GPIO_Port};
Sensor xSensorEnd =   {.pin = Sensor2_Pin, .port = Sensor2_GPIO_Port};
Motor yMotor = {.pinPul = Motor2Pul_Pin, .portPul = Motor2Pul_GPIO_Port, .pinDir = Motor2Dir_Pin,
	.portDir = Motor2Dir_GPIO_Port, .pinEna = Motor2Ena_Pin, .portEna = Motor2Ena_GPIO_Port};
Sensor ySensorStart = {.pin = Sensor3_Pin, .port = Sensor3_GPIO_Port};
Sensor ySensorEnd =   {.pin = Sensor4_Pin, .port = Sensor4_GPIO_Port};
Sensor unusedSensor = {.pin = Sensor5_Pin, .port = Sensor5_GPIO_Port};


void init() {
	// Resetting
	motorReset(&xMotor);
	motorReset(&yMotor);

	//motorSetTarget(&xMotor, -1.0);
	//motorSetTarget(&yMotor, -1.0);
}

void loop() {
	// Data already getting by interuptions

	// Check sensors
	if (sensorIsPulled(&xSensorStart)) {
		motorReachStart(&xMotor);
	}
	if (sensorIsPulled(&xSensorEnd)) {
		motorReachEnd(&xMotor);
	}
	if (sensorIsPulled(&ySensorStart)) {
		motorReachStart(&yMotor);
	}
	if (sensorIsPulled(&ySensorEnd)) {
		motorReachEnd(&yMotor);
	}


	// Movement of motors
	motorCheckStep(&xMotor);
	motorCheckStep(&yMotor);

	// Checking motor status
	// !


	// Send USB data
	if (motorIsFinish(&xMotor) && motorIsFinish(&yMotor)) {
		//sendUSBends();
	} else {
		/*static int i = 0;
		if (i % 10 == 0) {
			sendUSBalive();
		}
		i++;*/
	}

	// Blinking of first led
	static uint8_t led = 1;
	HAL_GPIO_WritePin(LD1_GPIO_Port, LD1_Pin, led);
	led ^= 1;

	// Sleeping
	HAL_Delay(1);
}
