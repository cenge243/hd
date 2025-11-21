#include <ESP8266WiFi.h>
#include <Ticker.h>
#include <AsyncMqttClient.h>
#include "config.h"
#include "sswifi.h"
#include "ssmqtt.h"
#include "smartsocket.h"
#include <LittleFS.h>
#include "ssfile.h"
#include "sstime.h"
#include "ssota.h"
#include "BL0942.h"

#define WIFI_SSID "My_Wi-Fi"
#define WIFI_PASSWORD "my-awesome-password"

#define MQTT_HOST IPAddress(39,101,79,82)
#define MQTT_PORT 1883
//39.101.79.82

#define STATE_FILE "/state.json"

//unsigned char ntp_init_flag = 0;
//NTPClient timeClient(ntpUDP,"pool.ntp.org",8*3600);
const char* softap_ssid1 = "ESP8266-AP";
const char* softap_password1 = "";
WiFiEventHandler wifiConnectHandler;
WiFiEventHandler wifiDisconnectHandler;
WiFiEventHandler wifiManager;

extern AsyncMqttClient mqttClient;

void loopKeyTask()
{
  unsigned long hold_time = getKeyHoldTime();
  if(hold_time > 0 && hold_time < 1000)
  {
    set_relay_flag=1;
  }
  else if(hold_time >=1000 && hold_time<5000)
  {
    Serial.println("重启");
    ESP.restart();
  }
  else if(hold_time >=5000)
  {
    Serial.println("恢复出厂设置");

  }
}

void initEspdevState()
{
  espDevState.dianliu=0.0;
  espDevState.dianya=0.0;
  espDevState.gonglu=0.0;
  espDevState.lsydianliang=0.0;
  espDevState.r1=0;
}

void setDevice()
{
  if(1==espDevState.r1)
  {

  }

}

void setup()
{
  pinMode(LED_PIN,OUTPUT);
  pinMode(KEY_PIN,INPUT_PULLUP);
  setLEDOff();

  Serial.begin(74880);
  // Serial.println("  ");
  // Serial.println("智能插座设备启动中...");
  InitNetConfig();
  WiFiManager wifiManager;
  while(!wifiManager.autoConnect(softap_ssid1,softap_password1))
  {
    delay(3000);
    Serial.println("autoConnec配置接超时，正在重试...");
  }
  stopBlink();
  setLEDOn();
  initmqtt();
  sendDiscoveryMsg();

//   refreshTime(millis());
//   Serial.print("OTA测试 2");
//   startBlink(2000);
//  // initwebota();
  // refreshTime(millis());
  // Serial.print("OTA测试3");
  // startBlink(2000);
  // Serial.println("");
  // Serial.println("WiFi连接成功");
  // Serial.println(WiFi.SSID());
  // Serial.println(WiFi.localIP());

  // MDNS.begin("esp8266");
  // httpUpdater.setup(&httpServer);
  // httpServer.begin();
  // MDNS.addService("http","tcp",80);
  // Serial.print("HTTPUpdateServer已经准备完毕,可通过http://");
  // Serial.print(WiFi.localIP());
  // Serial.println("/update或http://esp8266.local/update来访问OTA页面更新");

  // Serial.print("程序上电或复位");
  // if(!LittleFS.begin())
  // {
  //   Serial.println("打开littleFS失败.");
  //   return;
  // }
  // File file = LittleFS.open(COUNT_FILE,"r");
  // if(file)
  // {
  //   String countStr=file.readStringUntil('\n');
  //   file.close();
  //   Serial.println("当前次数:"+countStr);
  // }
  // else 
  // {
  //   Serial.print("在此路径下，无法打开文件：");
  //   Serial.println(COUNT_FILE);
  // }
  // InitNetConfig();

  // WiFiManager wifiManager;
  // while(!wifiManager.autoConnect())
  // {
  //   delay(3000);
  //   Serial.println("autoConnect 配置超时,正在重新配网");
  // }
  // stopBlink();
  // saveNetConfig(&netconfig);
  // refreshTime(millis());
  // Serial.print("OTA测试 1");
  // startBlink(2000);
  //timeClient.begin();
  // initmqtt();
  // int mqtt_err_cnt=0;
  // while(mqtt_connect_flag==0)
  // {
  //   delay(1000);
  //   Serial.print(".");
  //   if(mqtt_err_cnt++>10)
  //   break;
  // }
  //  mqttClient.onConnect(onMqttConnect);
  //  mqttClient.onDisconnect(onMqttDisconnect);
  //  mqttClient.onMessage(onMqttMessage);
  // mqttClient.setServer(MQTT_HOST,MQTT_PORT);

  //connectToMqtt();
}
//extern AsyncMqttClient mqttClient;

void loop()
{
  // if(isKeyPressed())
  // {
    // Serial.println("发布按键按下的消息");
    // //mqttClient.publish("youdao/202310733103/test",1,true,"BUTTON_PRESSED");
    // sendMqttMessageOnce("BUTTON_PRESSED");
  //   timeClient.update();
  //   if(timeClient.isTimeSet())
  //   {
  //     Serial.print("当前时间:");
  //     Serial.println(timeClient.getFormattedTime());
  //   }
  //   else
  //   {
  //     Serial.println("NTP同步失败.");
  //   }
  // }
  //   File file = LittleFS.open(COUNT_FILE,"r");
  //   if(!file)
  //   {
  //     Serial.println("打开文件失败");
  //     return;
  //   }
  //   int count = file.parseInt();
  //   file.close();
  //   count++;
  //   file = LittleFS.open(COUNT_FILE,"w");
  //   if(!file)
  //   {
  //     Serial.println("写入文件失败");
  //     return;
  //   }
  //   file.print(count);
  //   file.close();
  //   Serial.println("按键按下了"+String(count)+"次");
  // }
  // refreshTime(millis());
  // if(isKeyPressed())
  // {
  //   Serial.print("当前时间");
  //   Serial.println(getNtpTime());
  // }
  // httpServer.handleClient();
  // MDNS.update();
  //loopwebota();
  // refreshTime(millis());
  // if(isKeyPressed())
  // {
  //   Serial.print("按下按键，使用http OTA更新固件。");
  //   httpOta();

  // }
 // loopwebota();
  loopKeyTask();
  if(set_relay_flag)
  {
    set_relay_flag=0;

  }
  testMagneticRealy();
}
