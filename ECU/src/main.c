/**
 * @file main.c
 * @brief Main entry point for Mini Rocket ECU Simulator (FreeRTOS POSIX)
 */

#include <stdio.h>
#include "FreeRTOS.h"
#include "task.h"
#include "ecu_tasks.h"
#include "platform.h"

int main(void)
{
    PLATFORM_PRINTF("=== Mini Rocket ECU + Intelligent OBC Simulator Started ===\n");
    PLATFORM_PRINTF("Running with FreeRTOS POSIX port\n\n");

    /* Create tasks */
    xTaskCreate(vSensorAcquisitionTask, "SensorTask",  2048, NULL, 3, NULL);
    xTaskCreate(vEngineControlTask,     "ControlTask", 2048, NULL, 4, NULL);
    xTaskCreate(vIntelligentOBCTask,    "IntelligentOBC", 2048, NULL, 2, NULL);

    vTaskStartScheduler();

    /* Should never reach here */
    PLATFORM_PRINTF("Error: Scheduler failed to start!\n");
    return -1;
}

/**
 * @brief Hook function called when a stack overflow is detected
 *        (required when configCHECK_FOR_STACK_OVERFLOW == 2)
 */
void vApplicationStackOverflowHook(TaskHandle_t xTask, char *pcTaskName)
{
    (void)xTask;
    (void)pcTaskName;

    printf("\n\n");
    printf("************************************************************\n");
    printf("ERROR: Stack Overflow detected in task: %s\n", pcTaskName);
    printf("************************************************************\n");
    printf("\n");

    /* In a real system you would reset or enter safe state */
    for (;;)
    {
        /* Infinite loop to halt execution */
    }
}

/**
 * @brief Hook for malloc failure (optional but good practice)
 */
void vApplicationMallocFailedHook(void)
{
    printf("\n\n");
    printf("************************************************************\n");
    printf("ERROR: Malloc failed - Not enough heap memory!\n");
    printf("************************************************************\n");
    printf("\n");

    for (;;)
    {
        /* Halt */
    }
}