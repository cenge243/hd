
#ifndef __ssota_H__
#define __ssota_H__

#include <ESP8266HTTPUpdateServer.h>
#include <ESP8266HTTPUpdateServer.h>
#include <ESP8266webServer.h>
#include <ESP8266WiFi.h>
#include <WiFiManager.h>
#include <ESP8266mDNS.h>


extern ESP8266WebServer httpServer;
extern ESP8266HTTPUpdateServer httpUpdater;
void initwebota();
void loopwebota();

#endif