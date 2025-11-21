#include "config.h"

NetworkConfiguration netconfig;

EspDevState espDevState;

char const* softap_ssid="ESP8266-AP";

char const* softap_passwd="";

unsigned long sta_connect_timeout = 30;
unsigned long softap_connect_timeout = 30;

unsigned long sync_interval = 30000; // 同步间隔，单位为毫秒

unsigned int read_bl0942_flag = 0;
unsigned int mqtt_report_flag = 0;
unsigned int set_relay_flag = 0;
unsigned int mqtt_connect_flag = 0;
