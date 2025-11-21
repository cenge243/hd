
#ifndef __smartsocket_H__
#define __smartsocket_H__
#include "config.h"
#include "Ticker.h"
#include "io.h"

void enableRelay();
char setRelayAction(char action);
char getRelayAction();
void relayTimerCallback();
void testMagneticRelayTimer();

#endif