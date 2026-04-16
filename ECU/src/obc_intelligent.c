/**
 * @file obc_intelligent.c
 * @brief Intelligent OBC that monitors telemetry and reacts to high temperature
 */

#include "FreeRTOS.h"
#include "task.h"
#include "can_handler.h"
#include "can_protocol.h"
#include "engine_control.h"
#include <stdio.h>

#define OBC_HIGH_TEMP_THRESHOLD 250.0f // °C - critical threshold

static float lastReceivedTemp = 0.0f;

/* Callback called when telemetry arrives from ECU */
void OBC_ProcessTelemetry(float temperature, uint8_t fault, uint8_t status)
{
    lastReceivedTemp = temperature;

    printf("[OBC] Received telemetry | Temp: %.1f°C | Fault: %d | Status: %d\n", 
           temperature, fault, status);

    /* Intelligent reaction: automatic shutdown on over-temperature */
    if (temperature > OBC_HIGH_TEMP_THRESHOLD && status != 3) {
        printf("[OBC] CRITICAL: Temperature %.1f°C > %.1f°C → Sending automatic SHUTDOWN!\n", 
               temperature, OBC_HIGH_TEMP_THRESHOLD);
        CAN_ReceiveCommand(CMD_SHUTDOWN);
    }
}

/* Task that simulates the OBC sending initial commands + monitoring */
void vIntelligentOBCTask(void *pvParameters)
{
    (void)pvParameters;

    printf("\n=== Intelligent OBC Started ===\n");
    printf("Monitoring telemetry and will react to high temperature...\n\n");

    vTaskDelay(pdMS_TO_TICKS(1000));

    /* Initial sequence */
    printf("[OBC] Sending ARM command\n");
    CAN_ReceiveCommand(CMD_ARM);
    vTaskDelay(pdMS_TO_TICKS(2000));

    printf("[OBC] Sending FIRE command\n");
    CAN_ReceiveCommand(CMD_FIRE);

    /* The task stays alive to keep monitoring */
    for (;;)
    {
        vTaskDelay(pdMS_TO_TICKS(500));   // Check every 500ms
    }
}