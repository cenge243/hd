#include "BL0942.h"
const int BL0942_TEMP_LENGTH = 68; //BL0942临时字符串的长度，仅用作调试
const int BL0942_DATA_LENGTH = 23; // 假设数组的长度为23
const unsigned long BL0942_TIMEOUT = 2000; // 设置串口接收超时时间

#define V_REF 1.218
#define RL_CURRENT 1
#define R2_VOLTAGE 1950
#define R1_VOLTAGE 0.51

uint8_t* waitBl0942Data()
{
    static uint8_t buffer[BL0942_TEMP_LENGTH+1];
    unsigned long startMillis = millis();
    while(millis()-startMillis<BL0942_TIMEOUT)
    {
        ESP.wdtFeed();
        if(Serial.available()>0)
        {
            char firstChar=Serial.read();
            if(firstChar==0x55)
            {
                buffer[0]=firstChar;
                Serial.readBytes(buffer+1,BL0942_TEMP_LENGTH-1);
                buffer[BL0942_TEMP_LENGTH]='\0';
                return buffer;
            }
            else{
                delay(1);
            }
        }
    }
    Serial.println("如果没有足够的数据或第一个字符不是'5',数据读取错误.");
    return NULL;
}

int readBl0942()
{
    Serial.write((byte)0x58);
    Serial.write((byte)0xAA);
    
    ESP.wdtFeed();
    Serial.println("请在1秒内返回数据。后续延时可取消");
    uint8_t* data=waitBl0942Data();
    if(data!=NULL)
    {
        Serial.println("收到如下数据:");
        Serial.println(String((char*)data));

        Serial.println("数据解析如下：");
        for(int i=0;i<BL0942_DATA_LENGTH;++i)
        {
            Serial.print(data[i],HEX);
            Serial.print(",");
        }
        
        unsigned int check_sum = 0x58;
        for(int i=0;i<BL0942_DATA_LENGTH-1;++i)
        {
            check_sum+=data[i];
        }

        check_sum = (~(check_sum&0xFF))&0xFF;
        if(check_sum == data[BL0942_DATA_LENGTH-1])
        {
             Serial.print(" ");
            Serial.print("校验计算结果:");
            Serial.println(check_sum,HEX);


            float current = getCurrent(data);
            Serial.print("当前电流(mA):");
            Serial.println(current);

            float volt = getVoltage(data);
            Serial.print("当前电压(V):");
            Serial.println(volt);

            float power = getActivePower(data);
            Serial.print("当前有功功率(W):");
            Serial.println(power);

            float energy = getEnergy(data);
            Serial.print("历史用电量(kwh)");
            Serial.println(energy);
        
            Serial.println(" ");
            return 1;
        }
        return 0;
    }
    return 0;
}

uint8_t* converHexStringToByteArray(const char* hexString)
{
    static uint8_t byteArray[BL0942_DATA_LENGTH];
    for(int i=0;i<BL0942_DATA_LENGTH;++i)
    {
        char temp[3]={hexString[i*3],hexString[i*3+1],'\0'};
        byteArray[i]=strtoul(temp,NULL,16);
    }
    return byteArray;
}

float getCurrent(uint8_t* byteArray)
{
    uint32_t parm = 0;
    parm=((uint32_t)byteArray[3]<<16)+((uint32_t)byteArray[2]<<8)+byteArray[1];
    float current = (float)parm * V_REF*1000/(305978*RL_CURRENT);
    return current;
} 

float getVoltage(uint8_t* byteArray)
{
    uint32_t parm = 0;
    parm = ((uint32_t)byteArray[6]<<16)+((uint32_t)byteArray[5]<<8)+byteArray[4];
    float voltage = (float) parm *V_REF*(R2_VOLTAGE+R1_VOLTAGE)/(73989*R1_VOLTAGE*1000);
    return voltage;
}

float getActivePower(uint8_t* byteArray)
{
    uint8_t parm = 0;
    parm = ((uint32_t)byteArray[12]<<16)+((uint32_t)byteArray[11]<<8)+byteArray[10];
    byte flag = bitRead(byteArray[12],7);
    if(1==flag)
    {
        parm = 0xFFFFFF - parm +1;
    }
    float power = (float)parm * V_REF*V_REF*(R2_VOLTAGE+R1_VOLTAGE)/(3537*RL_CURRENT*R1_VOLTAGE*1000);
    return power;
}

float getEnergy(uint8_t* byteArry)
{
    uint32_t parm = 0;
    parm = ((uint32_t)byteArry[15]<<16)+((uint32_t)byteArry[14]<<8)+byteArry[13];
    float energy = (float)parm * 1638.4 * 256 * V_REF*V_REF*(R2_VOLTAGE+R1_VOLTAGE)/(3600000.0*3537*RL_CURRENT*R1_VOLTAGE*1000);
    return energy;
}