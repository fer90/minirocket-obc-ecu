/**
 * @file main.c
 * @brief Main entry point for Mini Rocket ECU Simulator (FreeRTOS POSIX)
 */

#include <stdio.h>
#include "FreeRTOS.h"
#include "task.h"
#include "ecu_tasks.h"

int main(void)
{
    printf("=== Mini Rocket ECU + OBC Simulator Started ===\n");
    printf("Running with FreeRTOS POSIX port\n\n");

    /* Create ECU tasks */
    xTaskCreate(vSensorAcquisitionTask, "SensorTask", 1024, NULL, 3, NULL);
    xTaskCreate(vEngineControlTask, "ControlTask", 1024, NULL, 4, NULL);

    /* Create Intelligent OBC task */
    xTaskCreate(vIntelligentOBCTask, "IntelligentOBC", 1024, NULL, 2, NULL);

    /* Start the scheduler */
    vTaskStartScheduler();

    /* Should never reach here */
    printf("Error: Scheduler failed to start!\n");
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