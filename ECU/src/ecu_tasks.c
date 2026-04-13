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
        /* Simulate realistic rocket engine temperature behavior */
        EngineState_t currentState = Engine_GetState();

        if (currentState == ENGINE_STATE_FIRING) {
            /* Fast and aggressive temperature rise when the engine is firing */
            simulated_temperature += 15.0f + ((float)rand() / RAND_MAX) * 10.0f;
        } 
        else if (currentState == ENGINE_STATE_SHUTDOWN) {
            /* Cool down after shutdown */
            simulated_temperature -= 3.0f + ((float)rand() / RAND_MAX) * 4.0f;
            if (simulated_temperature < 20.0f) simulated_temperature = 20.0f;
        } 
        else {
            /* Slow natural variation when idle or armed */
            simulated_temperature += ((float)rand() / RAND_MAX) * 3.0f - 1.5f;
        }

        /* Prevent unrealistic values */
        if (simulated_temperature < 10.0f)  simulated_temperature = 10.0f;
        if (simulated_temperature > 280.0f) simulated_temperature = 280.0f;

        /* Very low probability of random fault (only when firing) */
        if (currentState == ENGINE_STATE_FIRING && (rand() % 80) == 0) {
            simulated_fault = 1;
        } else if (simulated_fault && (rand() % 5) == 0) {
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