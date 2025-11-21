
#ifndef __ssmqtt_H__
#define __ssmqtt_H__
#include "config.h"
#include "io.h"
#include <ESP8266WiFi.h>
#include <ESP8266WiFi.h>
#include <Ticker.h>
#include <AsyncMqttClient.h>
#include <ArduinoJson.h>

String getMqttClientID();
String getMqttSubscribeTopic();
String getMqttpublishTopic();
void connectToMqtt();
void sendMqttMessageOnce(const char* payload);
void onMqttConnect(bool sessionPresent);
void mqttDisonnectTimerHook();
void onMqttDisconnect(AsyncMqttClientDisconnectReason reason);
void onMqttMessage(char* topic, char* payload, AsyncMqttClientMessageProperties properties, size_t len, size_t index, size_t total);
void initmqtt();
void sendDiscoveryMsg();

#endif