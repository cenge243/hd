#include "smartsocket.h"
char global_relay_state;
char global_relay_action;
Ticker relaytimer;

void relayTimerCallback();

void enableRelay()
{
    pinMode(INA_PIN,OUTPUT);
    pinMode(INB_PIN,OUTPUT);
    Serial.println("磁保持继电器初始化");
    global_relay_state=RELAY_FREE;
    relaytimer.attach_ms(100,relayTimerCallback);
    setRelayAction(RELAY_OFF);
}

char setRelayAction(char action)
{
    if(global_relay_state==RELAY_FREE)
    {
        global_relay_state=RELAY_DRIVE;
        global_relay_action=action;
        return 1;
    }
    return 0;
}

char getRelayAction()
{
    return global_relay_action;
}

void relayTimerCallback()
{
    switch (global_relay_state)
    {
    case RELAY_FREE:
        break;
    case RELAY_DRIVE:
        if(global_relay_action==RELAY_ON)
        {
            setRelayOn();
            Serial.println("开启继电器");    
        }
        else if(global_relay_action==RELAY_OFF)
        {
            setRelayOff();
            Serial.println("关闭继电器,时间：");
        }
        global_relay_state=RELAY_KEEP;
        Serial.println(millis());
        break;
    case RELAY_KEEP:
        setRelayKeep();
        global_relay_state=RELAY_FREE;
        Serial.print("继电器已设置完毕，时间：");
        Serial.println(millis()+100);
    default:
        break;
    }
}

void testMagneticRelayTimer()
{
    static bool relay_state=true;
    if(isKeyPressed())
    {
        relay_state=!relay_state;
    }
    else
    {
        return;
    }
    if(relay_state)
    {
        if(0==setRelayAction(RELAY_ON))
            Serial.print("继电器忙，设置失败!!!当前时间：");
    }
    else
    {
        if(0==setRelayAction(RELAY_OFF))
            Serial.print("继电器忙，设置失败!!!当前时间：");
    }
    Serial.println(millis());
}