#include "inf_key.h"

uint8_t Inf_get_key_press(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin)
{
    if(HAL_GPIO_ReadPin(GPIOx, GPIO_Pin) == GPIO_PIN_RESET)
    {
        vTaskDelay(10); // 消抖延时
        if(HAL_GPIO_ReadPin(GPIOx, GPIO_Pin) == GPIO_PIN_RESET)
        {
            while(HAL_GPIO_ReadPin(GPIOx, GPIO_Pin) == GPIO_PIN_RESET)
            {
                vTaskDelay(1); // 等待按键释放
            }
            return 1; // 按键被按下
        }
    }
    return 0; // 按键未被按下
}

Key_Type_Value Inf_get_key_value(void)
{
    // 获取上调按键的状态
    if(Inf_get_key_press(UP_GPIO_Port, UP_Pin))
    {
        return KEY_UP;
    }
    else if(Inf_get_key_press(DOWN_GPIO_Port, DOWN_Pin))
    {
        return KEY_DOWN;
    }
    else if(Inf_get_key_press(ALARM_EN_GPIO_Port, ALARM_EN_Pin))
    {
        return KEY_ALARM_EN;
    }
    else if(Inf_get_key_press(ALARM_FIVE_GPIO_Port,ALARM_FIVE_Pin))
    {
        return KEY_ALARM_FIVE;
    }

    //判断长按的逻辑
    if(HAL_GPIO_ReadPin(TIME_SET_GPIO_Port, TIME_SET_Pin) == GPIO_PIN_RESET)
    {
        vTaskDelay(10);
        if (HAL_GPIO_ReadPin(TIME_SET_GPIO_Port, TIME_SET_Pin) == GPIO_PIN_RESET)
        {
            TickType_t start_tick = xTaskGetTickCount();
            while (HAL_GPIO_ReadPin(TIME_SET_GPIO_Port, TIME_SET_Pin) == RESET)
            {
                vTaskDelay(1);
            }
            TickType_t end_tick = xTaskGetTickCount();
            if (end_tick - start_tick > 1000) // 长按超过2秒
            {
                return KEY_TIME_SET_LONG; // 长按
            }
            else
            {
                return KEY_TIME_SET; // 短按
            }
        }   
    }

    if(HAL_GPIO_ReadPin(ALARM_SET_GPIO_Port, ALARM_SET_Pin) == GPIO_PIN_RESET)
    {
        vTaskDelay(10);
        if (HAL_GPIO_ReadPin(ALARM_SET_GPIO_Port, ALARM_SET_Pin) == GPIO_PIN_RESET)
        {
            TickType_t start_tick = xTaskGetTickCount();
            while (HAL_GPIO_ReadPin(ALARM_SET_GPIO_Port, ALARM_SET_Pin) == RESET)
            {
                vTaskDelay(1);
            }
            TickType_t end_tick = xTaskGetTickCount();
            if (end_tick - start_tick > 1000) // 长按超过2秒
            {
                return KEY_ALARM_SET_LONG; // 长按
            }
            else
            {
                return KEY_ALARM_SET; // 短按
            }
        }   
    }
    // 没有按键按下
    return KEY_NONE;
}

LED_SW_Type_Value Inf_get_led_sw_value(void)
{
    if(HAL_GPIO_ReadPin(ALARM_SW_GPIO_Port, ALARM_SW_Pin) == GPIO_PIN_RESET)
    {
        return LED_ON;
    }
    else
    {
        return LED_OFF;
    }
}
LIGHT_SW_Type_Value Inf_get_light_sw_value(void)
{
    if(HAL_GPIO_ReadPin(LIGHT_GPIO_Port, LIGHT_Pin) == GPIO_PIN_RESET)
    {
        return LIGHT_ON;
    }
    else
    {
        return LIGHT_OFF;
    }
}
