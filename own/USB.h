#pragma once

#include "main.h"

void sendUSBRrequireCalibration();
void sendUSBRcalibrating();
void sendUSBfinished();
void sendUSBposition();
void sendUSBsensor();
void sendUSBstopped();

unsigned getValue(char* Buf, int* i, uint32_t Len);
void getUSBdata(char* Buf, uint32_t Len);
