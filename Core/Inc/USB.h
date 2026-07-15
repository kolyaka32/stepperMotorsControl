#pragma once

#include "main.h"


// Sending state
void sendUSBstate();
void sendUSBalarm();
void sendUSBRrequireCalibration();
void sendUSBRcalibrating();
void sendUSBfinished();
// Sending code with position
void sendUSBposition();
void sendUSBsensor();
void sendUSBstopped();

// Get new instructions
void getUSBdata(char* Buf, uint32_t Len);
// Special function for getting argument from text
unsigned getValue(char* Buf, int* i, uint32_t Len);
