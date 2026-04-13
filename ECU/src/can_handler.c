/**
 * @file can_handler.c
 * @brief Simulated CAN communication between ECU and OBC
 */

#include "can_handler.h"
#include "can_protocol.h"
#include "engine_control.h"
#include <stdio.h>

void CAN_SendTelemetry(float temperature, uint8_t fault)
{
    ECU_Telemetry_t telemetry = {
        .temperature_C = temperature,
        .pressure_bar  = 42,                    // simulated pressure
        .fault_code    = fault,
        .status        = (uint8_t)Engine_GetState()
    };

    printf("[CAN TX] ECU → OBC | Temp: %.1f°C | Fault: %d | Status: %d\n",
           telemetry.temperature_C, telemetry.fault_code, telemetry.status);
}

void CAN_ReceiveCommand(uint8_t command)
{
    printf("[CAN RX] OBC → ECU | Command: 0x%02X\n", command);
    Engine_HandleCommand(command);
}