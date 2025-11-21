
#ifndef __sswifi_H__
#define __sswifi_H__
#include "config.h"
#include "io.h"
#include <ESP8266WiFi.h>
#include <ESP8266httpUpdate.h>

void InitNetConfig();
void handleWifiHook(String &page);
void handleWifiSaveHook();
//void waitForWiFiConnect();
void httpOta();

#endif