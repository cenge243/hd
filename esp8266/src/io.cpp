#include "io.h"
#include <Ticker.h>

Ticker led_ticker;

void blinkLed(int times, int interval)
{
  // pinMode(LED_PIN, OUTPUT); // 设置LED_PIN为输出模式，如果已经初始化，则跳过该语句
  for(int i = 0; i < times; i++)
  { // 循环闪烁
    digitalWrite(LED_PIN, LED_ON); // 打开LED
    delay(interval); // 延时
    digitalWrite(LED_PIN, LED_OFF); // 关闭LED
    delay(interval); // 延时
  }
}

bool isKeyPressed()
{
  static uint8_t key_release_state = 1; // 按键释放的标志，为1代表释放
  if(key_release_state && (digitalRead(KEY_PIN) == KEY_PRESSED)) // 如果之前的按键已经释放，且当前有按键按下
  {
    delay(10); // 延时一段时间
    key_release_state = 0; // 记录当前按键未释放
    if(digitalRead(KEY_PIN) == KEY_PRESSED) 
    {
      return true; // 按键仍然按下，返回true
    }
//      mqttClient.publish("youdao/202310733103/test",1,true,"BUTTON_PRESSED");

  }
  else if(digitalRead(KEY_PIN) == KEY_RELEASED) // 如果当前没有按键按下
  {
    key_release_state = 1; // 标记按键已经释放
  }
  return false;
}

unsigned long getKeyHoldTime()
{
  static int last_key_state = KEY_RELEASED;
  static unsigned long first_press_time =0;
  int key_state=getkey();

  if(key_state == KEY_PRESSED && last_key_state == KEY_RELEASED)
  {
    first_press_time = millis();
    last_key_state = key_state;
    return 0;
  }
  else if(key_state == KEY_RELEASED&&last_key_state == KEY_PRESSED)
  {
    last_key_state = key_state;
    unsigned long hold_time =millis()-first_press_time;
    if(hold_time < 50)
    {
      return 0;
    }
    return hold_time;
  }
  return 0;
}

void testMagneticRealy()
{
  static bool realy_state=true;
  if(isKeyPressed())
  {
    realy_state=!realy_state;
    Serial.print("按下按键.当前继电器状态");
    Serial.println("realy_state");
  }
  else
  {
    return ;
  }
  if(realy_state)
  {
    setLEDOn();
    setRelayOn();
    Serial.println("接通继电器");
    delay(100);
    setRelayKeep();
    delay(100);
  }
  else
  {
    setLEDOff();
    setRelayOff();
    Serial.println("关闭继电器");
    delay(100);
    setRelayKeep();
    delay(100);
  }
}

void startBlinkHook()
{
  static bool led_state=true;
    led_state=!led_state;
  if(led_state)
  {
    setLEDOn();
  }
  else
  {
    setLEDOff();
  }
}

void startBlink(uint32_t interval)
{
  led_ticker.attach_ms(interval,startBlinkHook);
}

void stopBlink()
{
  setLEDOff();
  led_ticker.detach();
}