#ifndef __IO_H__
#define __IO_H__
#include "config.h"

#define setRelayOn() do{digitalWrite(INA_PIN,HIGH);digitalWrite(INB_PIN,LOW);}while(0)
#define setRelayOff() do{digitalWrite(INA_PIN,LOW);digitalWrite(INB_PIN,HIGH);}while (0)
#define setRelayKeep() do{digitalWrite(INA_PIN,LOW);digitalWrite(INB_PIN,LOW);}while (0)
#define setLEDOn() digitalWrite(LED_PIN,LED_ON);
#define setLEDOff()digitalWrite(LED_PIN,LED_OFF);
#define getkey() digitalRead(KEY_PIN);

void blinkLed(int times, int interval);
bool isKeyPressed();
void testMagneticRealy();
void startBlinkHook();
void startBlink(uint32_t interval);
void stopBlink();
unsigned long getKeyHoldTime();

#endif