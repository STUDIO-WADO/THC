/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * File Name          : freertos.c
  * Description        : Code for freertos applications
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "inf_key.h"
#include "inf_touch.h"
#include "inf_mic.h"
#include "inf_DS1302Z.h"
#include "inf_dht11.h"

#include "Com_debug.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
#define START_TASK_PRIO         1           
#define START_TASK_STACK_SIZE   128         
TaskHandle_t    start_task_handler;         
void start_task( void * pvParameters );     /* 任务函数 */

/* TASK1 任务函数
 * 描述: 主逻辑的任务
 */
#define TASK1_PRIO         2                /* 任务优先级 */
#define TASK1_STACK_SIZE   128              /* 任务栈大小 */
TaskHandle_t    task1_handler;              /* 任务句柄 */
void task1( void * pvParameters );          /* 任务函数 */

/* TASK2 任务函数
 * 描述: 控制LED的任务
 */
#define TASK2_PRIO         3                /* 任务优先级 */
#define TASK2_STACK_SIZE   128              /* 任务栈大小 */
TaskHandle_t    task2_handler;              /* 任务句柄 */
void task2( void * pvParameters );          /* 任务函数 */
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
uint16_t test_count = 0; 

Key_Type_Value key_value;
Key_Type_Value key_value_temp;
LED_SW_Type_Value led_sw_value;
LIGHT_SW_Type_Value light_sw_value;
Touch_Type_Value touch_value;
Mic_value mic_value;
uint8_t Year;
int8_t temperature;
int8_t humidity;
uint8_t DHT11_flag = 0;
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN Variables */
#if 0
/* USER CODE END Variables */
osThreadId defaultTaskHandle;

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */
// void StartDefaultTask(void const * argument); 添加 #endif
/* USER CODE END FunctionPrototypes */

void StartDefaultTask(void const * argument);
#endif
void MX_FREERTOS_Init(void); /* (MISRA C 2004 rule 8.1) */

/* GetIdleTaskMemory prototype (linked to static allocation support) */
void vApplicationGetIdleTaskMemory( StaticTask_t **ppxIdleTaskTCBBuffer, StackType_t **ppxIdleTaskStackBuffer, uint32_t *pulIdleTaskStackSize );

/* USER CODE BEGIN GET_IDLE_TASK_MEMORY */
static StaticTask_t xIdleTaskTCBBuffer;
static StackType_t xIdleStack[configMINIMAL_STACK_SIZE];

void vApplicationGetIdleTaskMemory( StaticTask_t **ppxIdleTaskTCBBuffer, StackType_t **ppxIdleTaskStackBuffer, uint32_t *pulIdleTaskStackSize )
{
  *ppxIdleTaskTCBBuffer = &xIdleTaskTCBBuffer;
  *ppxIdleTaskStackBuffer = &xIdleStack[0];
  *pulIdleTaskStackSize = configMINIMAL_STACK_SIZE;
  /* place for user code */
}
/* USER CODE END GET_IDLE_TASK_MEMORY */

/**
  * @brief  FreeRTOS initialization
  * @param  None
  * @retval None
  */
void MX_FREERTOS_Init(void) {
  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
  #if 0
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* definition and creation of defaultTask */
  osThreadDef(defaultTask, StartDefaultTask, osPriorityNormal, 0, 128);
  defaultTaskHandle = osThreadCreate(osThread(defaultTask), NULL);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  #endif
      xTaskCreate((TaskFunction_t )   start_task,
        (char *                 )   "start_task",
        (configSTACK_DEPTH_TYPE )   START_TASK_STACK_SIZE,
        (void *                 )   NULL,
        (UBaseType_t            )   START_TASK_PRIO,
        (TaskHandle_t *         )   &start_task_handler );
  /* USER CODE END RTOS_THREADS */

}

/* USER CODE BEGIN Header_StartDefaultTask */
#if 0
/**
  * @brief  Function implementing the defaultTask thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_StartDefaultTask */
void StartDefaultTask(void const * argument)
{
  /* USER CODE BEGIN StartDefaultTask */
  /* Infinite loop */
  for(;;)
  {
    osDelay(1);
  }
  /* USER CODE END StartDefaultTask */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */
#endif

void start_task( void * pvParameters )
{
    taskENTER_CRITICAL();               

    xTaskCreate((TaskFunction_t         )   task1,
                (char *                 )   "task1",
                (configSTACK_DEPTH_TYPE )   TASK1_STACK_SIZE,
                (void *                 )   NULL,
                (UBaseType_t            )   TASK1_PRIO,
                (TaskHandle_t *         )   &task1_handler );
                
    xTaskCreate((TaskFunction_t         )   task2,
                (char *                 )   "task2",
                (configSTACK_DEPTH_TYPE )   TASK2_STACK_SIZE,
                (void *                 )   NULL,
                (UBaseType_t            )   TASK2_PRIO,
                (TaskHandle_t *         )   &task2_handler );
    vTaskDelete(start_task_handler);
    taskEXIT_CRITICAL();                
}

void task1( void * pvParameters )
{
    while(dht11_init())
    {
        DHT11_flag = 1;
    }
    while(1)
    {
      // key_value = Inf_get_key_value();
      // if(key_value != KEY_NONE)
      // {
      //   key_value_temp = key_value;
      // }
      // led_sw_value = Inf_get_led_sw_value();
      // light_sw_value = Inf_get_light_sw_value();
      // touch_value = Inf_get_touch_value();

      // mic_value = Inf_get_mic_value();
      // Inf_DS1302Z_Write_Byte(DS1302Z_YEAR_REG,0x25);
      // Year = Inf_DS1302Z_Read_Byte(DS1302Z_YEAR_REG);
			
      
      DHT11_flag = dht11_read_data(&temperature, &humidity);
      
      vTaskDelay(1000);
    }
}

void task2( void * pvParameters )
{
    while(1)
    {
//        test_count++;
//        if(test_count >= 1000)
//        {
//            test_count = 0;
//        }
        vTaskDelay(1000);
    }
}

/* USER CODE END Application */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
