#include "ssmqtt.h"

AsyncMqttClient mqttClient;
Ticker mqttReconnectTimer;

String mqtt_subscribe_topic;
String mqtt_client_id;
String mqtt_publish_topic;


String getMqttClientID()
{
    uint32_t id=ESP.getChipId();
    String ClientID=model+"_"+id;
    return ClientID;
}

String getMqttSubscribeTopic()
{
    return netconfig.mqtt_topic+String("/ctl");
}

String getMqttpublishTopic()
{
    return netconfig.mqtt_topic+String("/rpt");
}

void connectToMqtt() {
  Serial.println("Connecting to MQTT...");
  mqttClient.connect();
}

void sendMqttMessageOnce(const char* payload)
{
  if(mqtt_connect_flag)
     mqttClient.publish(mqtt_publish_topic.c_str(),0,false,payload);
  else
    blinkLed(6,50);
  Serial.print("向主题");
  Serial.print(mqtt_publish_topic.c_str());
  Serial.print("推送了一个MQTT消息");
  Serial.println(payload);
}

void onMqttConnect(bool sessionPresent) {
  Serial.println("成功连接到MQTT服务器");
  mqttClient.subscribe(mqtt_subscribe_topic.c_str(),2);
  mqtt_connect_flag=1;

 // 发布版本信息
  char version[100] = "\0";
  sprintf(version, "{\"firmware\":%s , \"model\":%s}", firmware.c_str(), model.c_str());
  sendMqttMessageOnce(version);

}

void mqttDisonnectTimerHook()
{
  if(WiFi.isConnected())
  {
    if(mqttClient.connected())
    {
      Serial.println("关闭自动重连定时器.");
      mqttReconnectTimer.detach();
    }
    else
    {
      Serial.println("MQTT服务器断开了,尝试重连中");
      mqttClient.connect();
    }
  }
  else
  {
    Serial.println("WiFi断开，尝试重连...");
    WiFi.reconnect();
  }
}

void onMqttDisconnect(AsyncMqttClientDisconnectReason reason) {
  Serial.println("Disconnected from MQTT.");

  mqttReconnectTimer.attach(10,mqttDisonnectTimerHook);
  // if (WiFi.isConnected()) {
  //   mqttReconnectTimer.attach(10, mqttDisonnectTimerHook);
  // }
}

void onMqttMessage(char* topic, char* payload, AsyncMqttClientMessageProperties properties, size_t len, size_t index, size_t total)
{

  Serial.println("在"+String(topic)+"主题下收到消息："+String(payload));
  if(properties.retain)
  {
    Serial.println("收到保留消息，不处理.");
    return;
  }
  if(strcmp(topic,mqtt_subscribe_topic.c_str())==0)
  {
    if(strncmp(payload,"ON",len)==0)
    {
      setLEDOn();
    }
    else if(strncmp(payload,"OFF",len)==0)
    {
      setLEDOff();
    }
  }
  else{
    Serial.println("接收的主题并非预期的主题，暂不处理");
  }

}

void initmqtt()
{
  Serial.println("初始化MQTT.");
  mqtt_subscribe_topic=getMqttSubscribeTopic();
  mqtt_publish_topic=getMqttpublishTopic();
  mqtt_client_id=getMqttClientID();
  Serial.print("设置订阅主题：");
  Serial.println(mqtt_subscribe_topic);
  Serial.print("设备向该主题发布消息：");
  Serial.println(mqtt_publish_topic);
  Serial.print("客户ID");
  Serial.println(mqtt_client_id);
  mqttClient.setClientId(mqtt_client_id.c_str());

  mqttClient.onConnect(onMqttConnect);
  mqttClient.onDisconnect(onMqttDisconnect);

  mqttClient.onMessage(onMqttMessage);

  mqttClient.setKeepAlive(10);

  mqttClient.setCleanSession(false);

  mqttClient.setWill(mqtt_publish_topic.c_str(),2,false,"{\"online\":0}");

  Serial.println("连接MQTT Broker:"+netconfig.mqtt_broker+",端口："+netconfig.mqtt_port);

  mqttClient.setServer(netconfig.mqtt_broker.c_str(),netconfig.mqtt_port.toInt());

  if((netconfig.mqtt_username!=String(""))and(netconfig.mqtt_password!=String("")))
  {
    mqttClient.setCredentials(netconfig.mqtt_username.c_str(),netconfig.mqtt_password.c_str());
    Serial.print("用户名与密码:");
    Serial.print(netconfig.mqtt_username.c_str());
    Serial.println(netconfig.wifi_password.c_str());
  }
  Serial.println("尝试连接MQTT。。。");
  mqttClient.connect();
}


void sendDiscoveryMsg()
{
    Serial.println("成功连接到MQTT服务器。");

    // 订阅主题，QoS=2
    mqttClient.subscribe(mqtt_subscribe_topic.c_str(), 2);
    mqtt_connect_flag = 1;

    // 1. 发布固件版本信息
    char version[100] = {0};
    sprintf(version,
            "{\"firmware\":\"%s\",\"model\":\"%s\"}",
            firmware.c_str(), model.c_str());
    sendMqttMessageOnce(version);       // 假设该函数单次发布

    // 2. 构造 clientId
    String clientId = String(ESP.getChipId());

    /* ---------------- 继电器 Discovery ---------------- */
    String topic = String("homeassistant/switch/relay_") + clientId + "/config";

    DynamicJsonDocument doc(1024);

    doc["command_topic"]  = mqtt_subscribe_topic;
    doc["state_topic"]    = mqtt_publish_topic;

    JsonObject availability = doc["availability"].to<JsonObject>();
    availability["topic"]               = mqtt_publish_topic;
    availability["payload_available"]   = "1";
    availability["payload_not_available"] = "0";
    availability["value_template"]      = "{{value_json.online}}";

    doc["value_template"] = "{{value_json.relay}}";
    doc["unique_id"]      = "relay_" + clientId;
    doc["payload_on"]     = "{\"relay\":1}";
    doc["payload_off"]    = "{\"relay\":0}";
    doc["state_on"]       = "1";
    doc["state_off"]      = "0";

    JsonObject device = doc["device"].to<JsonObject>();
    device["identifiers"] = "smartsocket_" + clientId;
    device["name"]        = "smartsocket_" + clientId;
    device["manufacturer"]= "网易有道";
    device["model"]       = "youdao_smartsocket_teaching_version";
    device["hw_version"]  = "v1.1";
    device["sw_version"]  = "ESP8266+BL0942";

    String payload;
    serializeJson(doc, payload);
    mqttClient.publish(topic.c_str(), 1, true, payload.c_str());

    /* ---------------- 电流 Discovery ---------------- */
    topic = "homeassistant/sensor/current_" + clientId + "/config";
    doc.clear();
    doc["name"] = "current";
    doc["state_topic"] = mqtt_publish_topic;

    availability = doc["availability"].to<JsonObject>();
    availability["topic"]               = mqtt_publish_topic;
    availability["payload_available"]   = "1";
    availability["payload_not_available"] = "0";
    availability["value_template"]      = "{{value_json.online}}";

    doc["value_template"] = "{{value_json.current}}";
    doc["unit_of_measurement"] = "mA";
    doc["unique_id"] = "current_" + clientId;

    device = doc["device"].to<JsonObject>();
    device["identifiers"] = "smartsocket_" + clientId;

    serializeJson(doc, payload);
    mqttClient.publish(topic.c_str(), 1, true, payload.c_str());

    /* ---------------- 电压 Discovery ---------------- */
    topic = "homeassistant/sensor/volt_" + clientId + "/config";
    doc.clear();
    doc["name"] = "volt";
    doc["state_topic"] = mqtt_publish_topic;

    availability = doc["availability"].to<JsonObject>();
    availability["topic"]               = mqtt_publish_topic;
    availability["payload_available"]   = "1";
    availability["payload_not_available"] = "0";
    availability["value_template"]      = "{{value_json.online}}";

    doc["value_template"] = "{{value_json.volt}}";
    doc["unit_of_measurement"] = "V";
    doc["unique_id"] = "volt_" + clientId;

    device = doc["device"].to<JsonObject>();
    device["identifiers"] = "smartsocket_" + clientId;

    serializeJson(doc, payload);
    mqttClient.publish(topic.c_str(), 1, true, payload.c_str());

    /* ---------------- 功率 Discovery ---------------- */
    topic = "homeassistant/sensor/power_" + clientId + "/config";
    doc.clear();
    doc["name"] = "power";
    doc["state_topic"] = mqtt_publish_topic;

    availability = doc["availability"].to<JsonObject>();
    availability["topic"]               = mqtt_publish_topic;
    availability["payload_available"]   = "1";
    availability["payload_not_available"] = "0";
    availability["value_template"]      = "{{value_json.online}}";

    doc["value_template"] = "{{value_json.power}}";
    doc["unit_of_measurement"] = "W";
    doc["unique_id"] = "power_" + clientId;

    device = doc["device"].to<JsonObject>();
    device["identifiers"] = "smartsocket_" + clientId;

    serializeJson(doc, payload);
    mqttClient.publish(topic.c_str(), 1, true, payload.c_str());

    /* ---------------- 今日用电量 Discovery ---------------- */
    topic = "homeassistant/sensor/daily_energy_" + clientId + "/config";
    doc.clear();
    doc["name"] = "energy";
    doc["state_topic"] = mqtt_publish_topic;

    availability = doc["availability"].to<JsonObject>();
    availability["topic"]               = mqtt_publish_topic;
    availability["payload_available"]   = "1";
    availability["payload_not_available"] = "0";
    availability["value_template"]      = "{{value_json.online}}";

    doc["value_template"] = "{{value_json.energy}}";
    doc["unit_of_measurement"] = "Wh";
    doc["unique_id"] = "daily_energy_" + clientId;

    device = doc["device"].to<JsonObject>();
    device["identifiers"] = "smartsocket_" + clientId;

    serializeJson(doc, payload);
    mqttClient.publish(topic.c_str(), 1, true, payload.c_str());
}
