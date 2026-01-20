#ifndef __INF_DHT11_H__
#define __INF_DHT11_H__

#include "gpio.h"
#include "FreeRTOS.h"
#include "task.h"
#include "inf_DS1302Z.h"

#define DHT11_DATA_H HAL_GPIO_WritePin(DHT11_DATA_GPIO_Port, DHT11_DATA_Pin, GPIO_PIN_SET)
#define DHT11_DATA_L HAL_GPIO_WritePin(DHT11_DATA_GPIO_Port, DHT11_DATA_Pin, GPIO_PIN_RESET)
#define DHT11_DATA_READ HAL_GPIO_ReadPin(DHT11_DATA_GPIO_Port, DHT11_DATA_Pin)

// //初始化DHT11
// void Inf_DHT11_Init(void);

// //从DHT11读取数据
// void Inf_DHT11_Get_Data(int8_t* temperature, int8_t* humidity);

uint8_t dht11_init(void);
uint8_t dht11_check(void);
uint8_t dht11_read_data(int8_t *temp, int8_t *humi);


#endif
