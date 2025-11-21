#include "ssota.h"

char const *web_ota_address = "ssota";
char const *web_ota_username = "ssname";


ESP8266WebServer httpServer(80);
ESP8266HTTPUpdateServer httpUpdater;
char const *web_ota_password = "sspsd";

bool web_ota_flag=false;

// 初始化webota服务器
void initwebota()
{
    MDNS.begin(web_ota_address);
    httpUpdater.setup(&httpServer, web_ota_username, web_ota_password);
    httpServer.begin();
    MDNS.addService("http", "tcp", 80);
    Serial.print("HTTPUpdateServer已经准备完毕, 可通过http://");
    Serial.print(WiFi.localIP());
    Serial.println("/update或http://" + String(web_ota_address) + ".local/update来访问OTA更新页面。");

    web_ota_flag = true;
}

// webota的服务函数，在loop循环中调用
void loopwebota()
{
    if(web_ota_flag)
    {
        httpServer.handleClient();
        MDNS.update();
    }
}
