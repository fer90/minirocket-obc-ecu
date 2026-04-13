/**
 * @file engine_control.c
 * @brief Engine control logic and state machine for rocket motor
 */

#include "engine_control.h"
#include "can_protocol.h"
#include <stdio.h>

static EngineState_t currentState = ENGINE_STATE_IDLE;
static float currentTemperature = 25.0f;
static uint8_t currentFault = 0;
static uint16_t currentPressure = 0;

/* ====================== PUBLIC FUNCTIONS ====================== */

void Engine_Init(void)
{
    currentState = ENGINE_STATE_IDLE;
    printf("[Engine] Initialized in IDLE state\n");
}

void Engine_UpdateSensorData(float temperature, uint8_t fault)
{
    currentTemperature = temperature;
    currentFault = fault;
}

void Engine_ProcessControlLoop(void)
{
    switch (currentState)
    {
        case ENGINE_STATE_IDLE:
            /* Waiting for ARM command from OBC */
            break;

        case ENGINE_STATE_ARMED:
            /* Ready to fire - monitoring sensors */
            if (currentTemperature > 800.0f) {
                printf("[WARNING] High temperature while armed: %.1f°C\n", currentTemperature);
            }
            break;

        case ENGINE_STATE_FIRING:
            /* Active firing - critical monitoring */
            if (currentTemperature > 1350.0f || currentFault != 0) {
                printf("[CRITICAL] Over-temperature or fault detected! %.1f°C\n", currentTemperature);
                Engine_RequestShutdown();
            }
            break;

        case ENGINE_STATE_SHUTDOWN:
            /* Safe shutdown state */
            break;
    }
}

void Engine_SafetyCheck(void)
{
    if (currentFault && currentState != ENGINE_STATE_SHUTDOWN) {
        printf("[SAFETY] Fault detected - Forcing shutdown\n");
        Engine_RequestShutdown();
    }
}

void Engine_RequestShutdown(void)
{
    if (currentState != ENGINE_STATE_SHUTDOWN) {
        currentState = ENGINE_STATE_SHUTDOWN;
        printf("[Engine] EMERGENCY SHUTDOWN ACTIVATED\n");
        /* Trigger physical shutdown in real hardware */
    }
}

/* Command handler from OBC */
void Engine_HandleCommand(uint8_t command)
{
    switch (command)
    {
        case CMD_ARM:
            if (currentState == ENGINE_STATE_IDLE) {
                currentState = ENGINE_STATE_ARMED;
                printf("[Engine] Received ARM command - Now ARMED\n");
            }
            break;

        case CMD_FIRE:
            if (currentState == ENGINE_STATE_ARMED) {
                currentState = ENGINE_STATE_FIRING;
                printf("[Engine] FIRE command received - Engine FIRING!\n");
            }
            break;

        case CMD_SHUTDOWN:
            Engine_RequestShutdown();
            printf("[Engine] SHUTDOWN command received\n");
            break;

        default:
            printf("[Engine] Unknown command received: 0x%02X\n", command);
            break;
    }
}

EngineState_t Engine_GetState(void)
{
    return currentState;
}

const char* Engine_GetStateName(EngineState_t state)
{
    switch (state)
    {
        case ENGINE_STATE_IDLE:     return "IDLE";
        case ENGINE_STATE_ARMED:    return "ARMED";
        case ENGINE_STATE_FIRING:   return "FIRING";
        case ENGINE_STATE_SHUTDOWN: return "SHUTDOWN";
        default:                    return "UNKNOWN";
    }
}