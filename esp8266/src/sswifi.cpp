#include "sswifi.h"
#include <WiFiManager.h>
#include "ssfile.h"
#include "config.h"

extern  WiFiManager wifiManager;

// netconf初始化，避免netconf为空。
void InitNetConfig()
{
    // 从文件系统中读入参数
    loadNetConfig(&netconfig);

    // 如果文件系统中没有储存网络参数，则使用默认的参数
    if(netconfig.ota == "")
        netconfig.ota = default_ota;

    if(netconfig.mqtt_broker == "")
        netconfig.mqtt_broker = default_mqtt_broker;

    if(netconfig.mqtt_port == "")
        netconfig.mqtt_port = default_mqtt_port;

    if(netconfig.mqtt_username == "")
        netconfig.mqtt_username = default_mqtt_username;

    if(netconfig.mqtt_password == "")
        netconfig.mqtt_password = default_mqtt_password;

    if(netconfig.wifi_ssid == "")
        netconfig.wifi_ssid = default_wifi_ssid;

    if(netconfig.wifi_password == "")
        netconfig.wifi_password = default_wifi_password;

    if(netconfig.mqtt_topic == "")
    {
        // netconfig.ota = default_ota;
        // netconfig.mqtt_broker = default_mqtt_broker;
        // netconfig.mqtt_port = default_mqtt_port;
        // netconfig.mqtt_username = default_mqtt_username;
        // netconfig.mqtt_password = default_mqtt_password;
        netconfig.mqtt_topic = default_topic;
    }

    // 检查topic中是否包含"{defaultid}"
    int index = netconfig.mqtt_topic.indexOf("{defaultid}");
    if (index != -1)
    {
        // 如果包含，就用id替换"{defaultid"}，避免用户未修改topic造成不同设备同名
        uint32_t id = ESP.getChipId();
        netconfig.mqtt_topic.replace("{defaultid}", String(id));
    }
}

void handleWifiHook(String &page)
{
    page.replace("{default_ssid}",netconfig.wifi_ssid);
    page.replace("{default_password}",netconfig.wifi_password);
    page.replace("{default_ota}",default_ota);
    page.replace("{default_broker}",default_mqtt_broker);
    page.replace("{default_port}",default_mqtt_port);
    page.replace("{default_topic}",default_topic);
    page.replace("{default_mqtt_user}",default_mqtt_username);
    page.replace("{default_mqtt_password}",default_mqtt_password);
}

void handleWifiSaveHook()
{
    Serial.println("从页面获取内容：");
    Serial.println(netconfig.wifi_ssid);
    Serial.println(netconfig.wifi_password);
    Serial.println(netconfig.ota);
    Serial.println(netconfig.mqtt_broker);
    Serial.println(netconfig.mqtt_port);
    Serial.println(netconfig.mqtt_username);
    Serial.println(netconfig.mqtt_password);
    Serial.println(netconfig.mqtt_topic);
    saveNetConfig(&netconfig);
}

/*void waitForWifiConnect()
{
  // 清除ESP8266所存储的WiFi连接信息以便测试WiFiManager工作效果
  //wifiManager.resetSettings();
  //Serial.println("清除ESP8266 WiFi配置");

  // 获取ESP8266的芯片ID（序列号）
  uint32_t chipId = ESP.getChipId();

  // 将芯片ID转换为字符串
  String chipIdStr = String(chipId);

  // 拼接新的SSID
  String new_softap_ssid = chipIdStr + "_" + softap_ssid;

  // 将String转换为const char*
  const char *softap_ssid_char = new_softap_ssid.c_str();

  // 尝试自动连接，如果失败则重试
  while (!wifiManager.autoConnect(softap_ssid_char, softap_password))
  {
    delay(3000); // 等待3秒后再次尝试连接
    Serial.println("autoConnect配置连接超时，正在重试...");
  }
  stopBlink();
  Serial.println(" ");
  Serial.println("wifi连接成功:");
  Serial.println(WiFi.SSID());
  Serial.println(WiFi.localIP());
}*/


void httpOta()
{
    Serial.println("使用http OTA更新固件中。。。");
    WiFiClient client;
    ESPhttpUpdate.setLedPin(LED_PIN,LED_ON);
    t_httpUpdate_return ret=ESPhttpUpdate.update(client,netconfig.ota);

  switch(ret)
    {
     case HTTP_UPDATE_FAILED:
        Serial.printf("HTTP_UPDATE_FAILED Error (%d): %s", ESPhttpUpdate.getLastError(), ESPhttpUpdate.getLastErrorString().c_str());
        break;

    case HTTP_UPDATE_NO_UPDATES:  // 似乎并不起作用，即便固件完全相同，也会重新更新。
        Serial.println("HTTP_UPDATE_NO_UPDATES");
        break;

    case HTTP_UPDATE_OK:
        Serial.println("HTTP_UPDATE_OK");
        break;
    }
}