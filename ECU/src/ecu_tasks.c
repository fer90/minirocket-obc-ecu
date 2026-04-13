/**
 * @file ecu_tasks.c
 * @brief Implementation of FreeRTOS tasks for the Engine Control Unit Simulator
 */

#include "ecu_tasks.h"
#include "engine_control.h"
#include "can_protocol.h"
#include "can_handler.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/* Task handles */
TaskHandle_t xSensorTaskHandle = NULL;
TaskHandle_t xControlTaskHandle = NULL;

/* Simulated sensor data */
static float simulated_temperature = 25.0f;
static uint8_t simulated_fault = 0;

/* ====================== SENSOR ACQUISITION TASK ====================== */
void vSensorAcquisitionTask(void *pvParameters)
{
    (void)pvParameters;
    TickType_t xLastWakeTime = xTaskGetTickCount();

    printf("[Sensor Task] Started - Reading simulated thermal sensors\n");

    for (;;)
    {
        /* Simulate realistic temperature changes for a rocket engine */
        simulated_temperature += ((float)rand() / RAND_MAX) * 8.0f - 3.0f;  // small random walk

        /* Simulate occasional faults (rare) */
        if ((rand() % 500) == 0) {
            simulated_fault = 1;  // open circuit or over-temp
        } else if (simulated_fault && (rand() % 10) == 0) {
            simulated_fault = 0;
        }

        /* Update engine control with new reading */
        Engine_UpdateSensorData(simulated_temperature, simulated_fault);

        /* Send telemetry to OBC via simulated CAN */
        CAN_SendTelemetry(simulated_temperature, simulated_fault);

        /* Run at 100 Hz */
        vTaskDelayUntil(&xLastWakeTime, pdMS_TO_TICKS(10));
    }
}

/* ====================== ENGINE CONTROL TASK ====================== */
void vEngineControlTask(void *pvParameters)
{
    (void)pvParameters;

    printf("[Control Task] Started - Engine state machine active\n");

    Engine_Init();

    for (;;)
    {
        Engine_ProcessControlLoop();

        /* Safety check every 5ms */
        Engine_SafetyCheck();

        vTaskDelay(pdMS_TO_TICKS(5));
    }
}