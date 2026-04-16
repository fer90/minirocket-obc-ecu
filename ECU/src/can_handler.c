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
        .pressure_bar  = 42,
        .fault_code    = fault,
        .status        = (uint8_t)Engine_GetState()
    };

    const char* stateName = Engine_GetStateName(Engine_GetState());

    /* Intelligent OBC processing (no print here) */
    OBC_ProcessTelemetry(temperature, fault, telemetry.status);

    /* Clean single line output */
    printf("[CAN TX] ECU → OBC | Temp: %6.1f°C | Fault: %d | Status: %-8s (%d)\n",
           telemetry.temperature_C, 
           telemetry.fault_code, 
           stateName, 
           telemetry.status);
}

void CAN_ReceiveCommand(uint8_t command)
{
    printf("[CAN RX] OBC → ECU | Command: 0x%02X\n", command);
    Engine_HandleCommand(command);
}