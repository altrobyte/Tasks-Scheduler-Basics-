/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * File Name          : freertos.c
  * @course            : STM32 Professional — Altrobyte Automation
  * @author            : Pawan Meena
  ******************************************************************************
  */
/* USER CODE END Header */

#include "FreeRTOS.h"
#include "task.h"
#include "main.h"

/* USER CODE BEGIN Includes */
#include <stdio.h>
/* USER CODE END Includes */

/* USER CODE BEGIN Variables */
/* USER CODE END Variables */

/* USER CODE BEGIN FunctionPrototypes */
void StartLEDTask(void const * argument);
void StartCounterTask(void const * argument);
void StartUptimeTask(void const * argument);
/* USER CODE END FunctionPrototypes */

void vApplicationGetIdleTaskMemory(StaticTask_t **ppxIdleTaskTCBBuffer,
                                   StackType_t **ppxIdleTaskStackBuffer,
                                   uint32_t *pulIdleTaskStackSize)
{
  static StaticTask_t xIdleTaskTCBBuffer;
  static StackType_t  xIdleStack[configMINIMAL_STACK_SIZE];
  *ppxIdleTaskTCBBuffer   = &xIdleTaskTCBBuffer;
  *ppxIdleTaskStackBuffer = &xIdleStack[0];
  *pulIdleTaskStackSize   = configMINIMAL_STACK_SIZE;
}

/* USER CODE BEGIN Application */

/* ================================================================
 * TASK 1 — LED Blink every 500ms
 * vTaskDelay releases CPU to other tasks during the 500ms wait
 * HAL_Delay would BLOCK the CPU — never use it inside FreeRTOS tasks
 * ================================================================ */
void StartLEDTask(void const * argument)
{
    uint32_t toggleCount = 0;
    printf("[LED_TASK]     Started. Blinking every 500ms.\r\n");

    for (;;)
    {
        HAL_GPIO_TogglePin(LD2_GPIO_Port, LD2_Pin);
        toggleCount++;

        /* Print every 10 toggles — avoids flooding serial monitor */
        if (toggleCount % 10 == 0)
        {
            printf("[LED_TASK]     Toggle #%lu | LED %s\r\n",
                   toggleCount,
                   HAL_GPIO_ReadPin(LD2_GPIO_Port, LD2_Pin) ? "ON " : "OFF");
        }

        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

/* ================================================================
 * TASK 2 — Counter print every 1000ms
 * xTaskGetTickCount() gives current FreeRTOS time in ms
 * ================================================================ */
void StartCounterTask(void const * argument)
{
    uint32_t counter = 0;
    printf("[COUNTER_TASK] Started. Printing every 1000ms.\r\n");

    for (;;)
    {
        counter++;
        printf("[COUNTER_TASK] Count: %5lu | Time: %lu ms\r\n",
               counter,
               (uint32_t)xTaskGetTickCount());

        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

/* ================================================================
 * TASK 3 — Uptime print every 2000ms
 * ================================================================ */
void StartUptimeTask(void const * argument)
{
    uint32_t uptimeSeconds = 0;
    printf("[UPTIME_TASK]  Started. Printing every 2000ms.\r\n");
    printf("-------------------------------------------\r\n");
    printf("  Altrobyte Automation - Module 7A LIVE!  \r\n");
    printf("-------------------------------------------\r\n");

    for (;;)
    {
        uptimeSeconds += 2;

        printf("[UPTIME_TASK]  Uptime: %4lu sec\r\n", uptimeSeconds);

        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}

/* USER CODE END Application */
