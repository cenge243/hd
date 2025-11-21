
#ifndef __ssfile_H__
#define __ssfile_H__

#include <LittleFS.h>
#include "config.h"
#include <ArduinoJson.h>
#include <LittleFS.h>


String readFile(const String filepath);
void loadNetConfig(NetworkConfiguration* pcfg);
bool writeFile(const String filepath, String str);
void saveNetConfig(NetworkConfiguration * pcfg);

#endif