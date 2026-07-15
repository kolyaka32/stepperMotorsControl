
#include <usbd_cdc_if.h>
#include "task.h"


void sendUSBRrequireCalibration() {
	char letter = 'a';
	CDC_Transmit_FS((uint8_t*)&letter, sizeof(letter));
}

void sendUSBRcalibrating() {
	char letter = 'b';
	CDC_Transmit_FS((uint8_t*)&letter, sizeof(letter));
}

void sendUSBfinished() {
	char buffer[20];
	int length = snprintf(buffer, sizeof(buffer), "f%d %d",
		motorGetPosition(&xMotor), motorGetPosition(&yMotor));
	CDC_Transmit_FS((uint8_t*)buffer, length);
}

void sendUSBposition() {
	char buffer[20];
	int length = snprintf(buffer, sizeof(buffer), "p%d %d",
		motorGetPosition(&xMotor), motorGetPosition(&yMotor));
	CDC_Transmit_FS((uint8_t*)buffer, length);
}

void sendUSBsensor() {
	char buffer[5];
	buffer[0] = 'w';
	buffer[1] = '0' + ySensorEnd.state;
	buffer[2] = '0' + xSensorStart.state;
	buffer[3] = '0' + xSensorEnd.state;
	buffer[4] = '0' + ySensorStart.state;
	CDC_Transmit_FS((uint8_t*)buffer, sizeof(buffer));

	// Check, if end calibration
	if ((xSensorStart.state) && (ySensorStart.state)) {
		state = Working;
	}
}

void sendUSBstopped() {
	char buffer[20];
	int length = snprintf(buffer, sizeof(buffer), "s%d %d",
		motorGetPosition(&xMotor), motorGetPosition(&yMotor));
	CDC_Transmit_FS((uint8_t*)buffer, length);
}

void getUSBdata(char* _buf, uint32_t _len) {
	// ! Create text parser
	for (int i = 0; i < _len; ++i) {
		// Function argument
		unsigned arg = 0;
		// Deciding to do by message
		switch(_buf[i]) {
		case 'r':
			// Moving right
			state = Working;
			arg = getValue(_buf, &i, _len);
			motorSetMovePlus(&xMotor, arg);
			break;

		case 'l':
			// Moving left
			state = Working;
			arg = getValue(_buf, &i, _len);
			motorSetMoveMinus(&xMotor, arg);
			break;

		case 'u':
			// Moving up
			state = Working;
			arg = getValue(_buf, &i, _len);
			motorSetMovePlus(&yMotor, arg);
			break;

		case 'd':
			// Move down
			state = Working;
			arg = getValue(_buf, &i, _len);
			motorSetMoveMinus(&yMotor, arg);
			break;

		case 'x':
			// Set x motor speed
			arg = getValue(_buf, &i, _len);
			motorSetSpeed(&xMotor, arg);
			break;

		case 'y':
			// Set y motor speed
			arg = getValue(_buf, &i, _len);
			motorSetSpeed(&yMotor, arg);
			break;

		case 'h':
			// Code of stopping
			state = Stopped;
			motorSetStop(&xMotor);
			motorSetStop(&yMotor);
			break;

		case 'z':
			// Start calibration
			state = Calibration;
			// Move in minus infinitely
			motorSetMoveMinus(&xMotor, -1);
			motorSetMoveMinus(&yMotor, -1);
			break;

		case 'g':
			// Return current position
			sendUSBposition();
			break;

		default:
			break;
		}
	}
}

unsigned getValue(char* _buf, int* i, uint32_t _len) {
	unsigned value = 0;
	(*i)++;
	for (; *i < _len; ++(*i)) {
		if (_buf[*i] >= '0' && _buf[*i] <= '9') {
			value = value * 10 + _buf[*i] - '0';
		} else {
			(*i)--;
			return value;
		}
	}
	return value;
}

