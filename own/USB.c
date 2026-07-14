
#include <usbd_cdc_if.h>
#include "task.h"


void sendUSBalive() {
	char letter = 'a';  // Message a - alive
	CDC_Transmit_FS((uint8_t*)&letter, sizeof(letter));
}

void sendUSBdata(int _value) {
	char buffer[1];
	buffer[0] = _value;
	//buffer[1] = ' ';

	CDC_Transmit_FS((uint8_t*)buffer, sizeof(buffer));
}

void sendUSBends() {
	char letter = '\n';  // Message a - alive
	CDC_Transmit_FS((uint8_t*)&letter, sizeof(letter));
}

void getUSBdata(uint8_t* _buf, uint32_t* _len) {
	// Check message length
	if (*_len > 2) {
		// Deciding to do by message
		switch(_buf[0]) {
		case '0':
			// Nothing code
			break;

		case '2':
			// Code of check alive
			sendUSBalive();
			break;

		case '3':
			// Code of set new target
			//motorSetTarget(&xMotor, *(float*)(_buf + 1));
			//motorSetTarget(&yMotor, *(float*)(_buf + 5));
			motorSetTarget(&xMotor, -1.0);
			motorSetTarget(&yMotor, -1.0);
			// ! Required to test correction
			break;

		case '4':
			// Code of set new speed
			//motorSetSpeed(&xMotor, *(float*)(_buf + 1));
			//motorSetSpeed(&yMotor, *(float*)(_buf + 5));
			motorSetTarget(&xMotor, 1.0);
			motorSetTarget(&yMotor, 1.0);
			break;

		case '5':
			// Code of stopping
			motorStop(&xMotor);
			motorStop(&yMotor);
			break;

		case '6':
			// Code of continue
			motorContinue(&xMotor);
			motorContinue(&yMotor);
			break;

		default:
			break;
		}
	}
}

