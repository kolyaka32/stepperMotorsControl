#pragma once

#include "main.h"

void sendUSBalive();
void sendUSBdata(int value);
void sendUSBends();

void getUSBdata(uint8_t* Buf, uint32_t *Len);
