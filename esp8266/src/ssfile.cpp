
#include "ssfile.h"

String readFile(const String filepath)
{
    String str ="";
    if(!LittleFS.begin())
    {
        Serial.println("打开littleFS失败.");
        return str;
    }
    File file=LittleFS.open(filepath,"r");
    if(!file)
    {
        Serial.print("在此路径下，无法打开文件:");
        Serial.println(filepath);
        return str;
    }
    str=file.readString();
    file.close();
    LittleFS.end();
    return str;
}

void loadNetConfig(NetworkConfiguration* pcfg)
{
    String str =readFile(NET_CONFIG_FILE);

    Serial.println("从网络配置文件中读取数据如下：");
    Serial.println(str);

    JsonDocument doc;
    DeserializationError error=deserializeJson(doc,str);
    if(error)
    {
        Serial.println("JSON文件解析错误.");
        return;
    }
    pcfg->ota=doc["ota"]?String(doc["ota"]):String("");
    pcfg->mqtt_broker=doc["mqtt_broker"]?String(doc["mqtt_broker"]):String("");
    pcfg->mqtt_port = doc["mqtt_port"]? String(doc["mqtt_port"]) : String("");
    pcfg->mqtt_username = doc["mqtt_username"]? String(doc["mqtt_username"]) : String("");
    pcfg->mqtt_password = doc["mqtt_password"]? String(doc["mqtt_password"]) : String("");
    pcfg->mqtt_topic = doc["mqtt_topic"]? String(doc["mqtt_topic"]) : String("");
    pcfg->wifi_password = doc["wifi_password"]? String(doc["wifi_password"]) : String("");
    pcfg->wifi_ssid = doc["wifi_ssid"]? String(doc["wifi_ssid"]) : String("");

}

bool writeFile(const String filepath, String str)
{
    Serial.print(filepath);
    Serial.println(":准备在此文件内写入以下内容：");
    Serial.println(str);

    String old = readFile(filepath);

    if(old==str)
    {
        return true;
    }

    if(!LittleFS.begin())
    {
        Serial.println("打开littleFS失败.");
        return false;
    }
    ESP.wdtFeed();

    File file=LittleFS.open(filepath,"w");
    if(!file)
    {
        Serial.println("打开该文件失败。");
        return false;
    }
    file.print(str);
    file.close();
    LittleFS.end();
    return true;
}

//保存文件系统中的网络参数配置
void saveNetConfig(NetworkConfiguration * pcfg)
{
    // 创建一个JsonDocument对象，用于存储解析后的JSON数据。
    JsonDocument  doc;
    doc["ota"] = pcfg->ota;
    doc["mqtt_broker"] = pcfg->mqtt_broker;
    doc["mqtt_port"] = pcfg->mqtt_port;
    doc["mqtt_username"] = pcfg->mqtt_username;
    doc["mqtt_password"] = pcfg->mqtt_password;
    doc["mqtt_topic"] = pcfg->mqtt_topic;
    doc["wifi_password"] = pcfg->wifi_password;
    doc["wifi_ssid"] = pcfg->wifi_ssid;

    String str;
    // 调用serializeJson函数将doc对象序列化为JSON字符串，并存储到str中。
    serializeJson(doc, str);
    // 调用writeFile函数将str写入名为statusconfig的文件中，以保存配置。
    if(false == writeFile(NET_CONFIG_FILE, str))
    {
        Serial.println("保存网络配置文件时出错！！！");
        return;
    }
}

// // 保存文件系统中的运行状态
// void saveOperatingState(OperatingState * pstate)
// {
//     // 创建一个JsonDocument对象，用于存储解析后的JSON数据。
//     JsonDocument doc;
//     doc["relay"] = pstate->relay;

//     String str;
//     // 调用serializeJson函数将doc对象序列化为JSON字符串，并存储到str中。
//     serializeJson(doc, str);
//     // 调用writeFile函数将str写入名为statusconfig的文件中，以保存配置。
//     if(false == writeFile(STATE_FILE, str))
//     {
//         Serial.println("保存运行状态参数时出错！！！");
//         return;
//     }
// }