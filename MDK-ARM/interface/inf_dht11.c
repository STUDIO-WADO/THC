#include "inf_dht11.h"

uint8_t DHT11_Timeout_Flag;
uint8_t data[5] = {0};

static void dht11_reset(void)
{
    DHT11_DATA_L;
    vTaskDelay(20); //拉低至少18ms
    DHT11_DATA_H;
    Inf_Delay_us(30);
}

uint8_t dht11_check(void)
{
    uint8_t retry = 0;
    uint8_t rval = 0;

    while(DHT11_DATA_READ && retry < 100)
    {
        retry++;
        Inf_Delay_us(1);
    }

    if(retry >= 100)
    {
        rval = 1;
    }
    else
    {
        retry = 0;
        while(!DHT11_DATA_READ && retry < 100)
        {
            retry++;
            Inf_Delay_us(1);
        }
        if(retry >= 100)
        {
            rval = 1;
        }
    }
    return rval;
}

uint8_t dht11_read_bit(void)
{
    uint8_t retry = 0;
    while(DHT11_DATA_READ && retry < 100)
    {
        retry++;
        Inf_Delay_us(1);
    }

    retry = 0;

    while(!DHT11_DATA_READ && retry < 100)
    {
        retry++;
        Inf_Delay_us(1);
    }

    Inf_Delay_us(40);

    if(DHT11_DATA_READ)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

static uint8_t dht11_read_byte(void)
{
    uint8_t i, data = 0;

    for(i = 0; i < 8; i++)
    {
        data <<= 1;
        data  |= dht11_read_bit();
    }
    return data;
}

uint8_t dht11_read_data(int8_t *temp, int8_t *humi)
{
    dht11_reset();

    if(dht11_check() == 0)
    {
        for(int i = 0; i < 5; i++)
        {
            data[i] = dht11_read_byte();
        }

        if(data[0] + data[1] + data[2] + data[3] == data[4])
        {
            *humi = data[0];
            *temp = data[2];

            if(data[3] & 0x80)
            {
                *temp = -*temp;
            }

            return 0; //成功
        }
        else
        {
            return 2; //校验错误
        }
    }
}

uint8_t dht11_init(void)
{
    DHT11_DATA_H;
    vTaskDelay(2000); //FreeRTOS启动之后

    dht11_reset();
    return dht11_check();
}

//初始化DHT11
// void Inf_DHT11_Init(void)
// {
//     DHT11_DATA_H;
//     vTaskDelay(2000); //FreeRTOS启动之后
// }

// //从DHT11读取数据
// void Inf_DHT11_Get_Data(int8_t* temperature, int8_t* humidity)
// {
//     uint8_t hum = 0;
//     uint8_t temp = 0;

//     //1 起始信号
//     DHT11_DATA_L;
//     vTaskDelay(20); //拉低至少18ms
//     DHT11_DATA_H;

//     //2 等待DHT11响应
//     //如果DHT11没有响应会一直卡在这里 添加超时处理

//     uint32_t timeout = 0xffffff;

//     while(DHT11_DATA_READ == GPIO_PIN_SET && timeout--)
//     {

//     }

//     while(DHT11_DATA_READ == GPIO_PIN_RESET && timeout--)
//     {

//     }

//     while(DHT11_DATA_READ == GPIO_PIN_SET && timeout--)
//     {

//     }

//     if(timeout == 0)
//     {
//         DHT11_Timeout_Flag = 1;
//         return;
//     }

//     //3 读取40位数据 (5字节)高位在前
//     for(int i = 0; i < 8; i++)
//     {
//         data[i] = 0;
//         for(int j = 0; j < 8; j++)
//         {
//             //等待低电平结束
//             while(DHT11_DATA_READ == GPIO_PIN_RESET)
//             {
//                 //等待拉高电平

//             }
//             Inf_Delay_us(40);

//             if(DHT11_DATA_READ == GPIO_PIN_SET)
//             {
//                 data[i] |= (1 << (7 - j));

//                 //等待高电平结束
//                 while(DHT11_DATA_READ == GPIO_PIN_SET)
//                 {

//                 }
//             }
//             else
//             {
                
//             }
//         }
//     }

//     uint32_t sum = data[0] + data[1] + data[2] + data[3];
//     if((uint8_t)sum == data[4])
//     {
//         hum = data[0];
//         temp = data[2];
//         if(data[3] & 0x80)
//         {
//             temp = -temp;
//         }

//         *humidity = hum;
//         *temperature = temp;
//         DHT11_Timeout_Flag = 0;
//     }
//     else
//     {
//         DHT11_Timeout_Flag = 2; //校验错误
//     }
// }
