#ifndef __BL0942_H__
#define __BL0942_H__

#include <Arduino.h>
#include "config.h"


uint8_t* waitBl0942Data();
int readBl0942();
uint8_t* converHexStringToByteArray(const char* hexString);
float getCurrent(uint8_t* byteArray);
float getVoltage(uint8_t* byteArray);
float getActivePower(uint8_t* byteArray);
float getEnergy(uint8_t* byteArry);

#endif