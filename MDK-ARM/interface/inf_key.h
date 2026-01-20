#ifndef __INF_KEY_H
#define __INF_KEY_H

#include "main.h"
#include "gpio.h"
#include "FreeRTOS.h"
#include "task.h"

typedef enum
{
    KEY_NONE = 0,
    KEY_TIME_SET,           //时间设置短按
    KEY_TIME_SET_LONG,      //时间设置长按
    KEY_UP,                 //上调
    KEY_DOWN,               //下调
    KEY_ALARM_SET,          //时钟设置短按
    KEY_ALARM_SET_LONG,     //时钟设置长按
    KEY_ALARM_EN,           //时钟使能
    KEY_ALARM_FIVE,         //5天闹钟
} Key_Type_Value;

typedef enum
{
    LED_OFF = 0,
    LED_ON,
}LED_SW_Type_Value;

typedef enum
{
    LIGHT_OFF = 0,
    LIGHT_ON,
}LIGHT_SW_Type_Value;


Key_Type_Value Inf_get_key_value(void);
LED_SW_Type_Value Inf_get_led_sw_value(void);
LIGHT_SW_Type_Value Inf_get_light_sw_value(void);

#endif
