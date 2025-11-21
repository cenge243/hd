#ifndef __CONFIG_H__
#define __CONFIG_H__

#include <Arduino.h>

// led引脚为2
#define LED_PIN 2
// led低电平点亮

#define LED_ON LOW
#define LED_OFF HIGH

#define KEY_PIN 0

#define KEY_PRESSED LOW
#define KEY_RELEASED HIGH // 按键未按下（默认状态），对应高电平

#define INA_PIN 4
#define INB_PIN 5

#define RELAY_FREE 1
#define RELAY_DRIVE 2
#define RELAY_KEEP 3

#define RELAY_ON 1
#define RELAY_OFF 2

#define NET_CONFIG_FILE "net.json"

const String default_wifi_ssid="P60";
const String default_wifi_password="123456789";

struct NetworkConfiguration
{
    String  wifi_ssid;
    String  wifi_password;
    String  ota;
    String  mqtt_broker;
    String  mqtt_port;
    String  mqtt_username;
    String  mqtt_password;
    String  mqtt_topic;
};

struct EspDevState
{
    int r1;
    float dianliu;
    float dianya;
    float gonglu;
    float lsydianliang;


};

//49.232.24.33
const String model = "youdao_smartsocket_teaching_version";
const String firmware = "ESP8266+BL0942(2025/4/7)";
const String default_ota = "http://39.101.79.82/firmware.bin";
const String default_mqtt_broker = "39.101.79.82";  // 如果是数字公网IP，不要添加http的前缀！
const String default_mqtt_port = "1883";
const String default_mqtt_username = "";
const String default_mqtt_password = "";
const String default_topic = "youdao/smartsocket/{defaultid}";

extern NetworkConfiguration netconfig;
extern EspDevState espDevState;

extern char const *softap_ssid;
extern char const *softap_password;
extern unsigned long sta_connect_timeout;
extern unsigned long softap_connect_timeout;

extern unsigned long sync_interval ; // 同步间隔，单位为毫秒
extern unsigned int read_bl0942_flag;
extern unsigned int mqtt_report_flag;
extern unsigned int set_relay_flag;
extern unsigned int mqtt_connect_flag;

#endif