/**
 * @file obc_simulator.c
 * @brief Simulates the Main Flight Computer (OBC) sending commands to ECU
 */

#include "FreeRTOS.h"
#include "task.h"
#include "can_handler.h"
#include "can_protocol.h"
#include "engine_control.h"
#include <stdio.h>

void vOBCSimulatorTask(void *pvParameters)
{
    (void)pvParameters;

    printf("\n=== OBC Simulator Started ===\n");
    printf("Sending realistic command sequence...\n\n");

    /* Give time for system to stabilize */
    vTaskDelay(pdMS_TO_TICKS(1000));

    /* Step 1: ARM */
    printf("[OBC] → Sending ARM command\n");
    CAN_ReceiveCommand(CMD_ARM);
    vTaskDelay(pdMS_TO_TICKS(1500));

    /* Step 2: FIRE */
    printf("[OBC] → Sending FIRE command\n");
    CAN_ReceiveCommand(CMD_FIRE);
    vTaskDelay(pdMS_TO_TICKS(3500));     // Give time for temperature to rise

    /* Step 3: SHUTDOWN */
    printf("[OBC] → Sending SHUTDOWN command\n");
    CAN_ReceiveCommand(CMD_SHUTDOWN);

    printf("\n=== OBC Simulation Sequence Completed ===\n");

    /* Keep task alive */
    for (;;)
    {
        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}