#include "sstime.h"

unsigned char ntp_init_flag=0;

WiFiUDP ntpUDP;

NTPClient timeClient(ntpUDP);

unsigned long last_sync_time = 0;

const char* ntpServers[] = {"ntp.aliyun.com", "ntp.tencent.com", "cn.ntp.org.cn", "cn.pool.ntp.org", "ntp.ntsc.ac.cn", "time.edu.cn"};
int currentNtpServer = 0; // 记录当前NTP服务器序号

// 获取格式化的时间
String getNtpTime()
{
    return timeClient.getFormattedTime();
}

void refreshTime(unsigned long now)
{
    if(ntp_init_flag == 0) // 初始化未成功，则设置服务器，当前服务器同步失败则立即更换服务器
    {
        ESP.wdtFeed();
        timeClient.setTimeOffset(8 * 3600);
        timeClient.setPoolServerName(ntpServers[currentNtpServer]);
        Serial.print("当前NTP服务器：");
        Serial.println(ntpServers[currentNtpServer]);
        timeClient.begin();
        Serial.print("设定NTP自动同步的时间间隔（毫秒）：");
        Serial.println(sync_interval);
        timeClient.update();
        ESP.wdtFeed();

        if (timeClient.isTimeSet()) // 如果成功设置时间了
        {
            ntp_init_flag = 1;
            Serial.print("当前时间：");
            Serial.println(timeClient.getFormattedTime());
        }
        else
        {
            Serial.println("NTP同步失败，稍后重试。");
            // 切换到下一个NTP服务器
            currentNtpServer = (currentNtpServer + 1) % (sizeof(ntpServers) / sizeof(ntpServers[0]));
        }
    }
    else // 只有NTP初始化成功后，才以较长的周期同步时间
    {
        if (now - last_sync_time >= sync_interval)
        { // 如果已经过了同步间隔
            timeClient.update(); // 更新时间
            Serial.print("自动同步时间：");
            Serial.println(timeClient.getFormattedTime());
            last_sync_time = now; // 记录上次同步时间
        }
    }
}