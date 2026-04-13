/**
 * @file engine_control.h
 * @brief Engine control logic and state machine definitions
 */

#ifndef ENGINE_CONTROL_H
#define ENGINE_CONTROL_H

#include <stdint.h>

typedef enum {
    ENGINE_STATE_IDLE = 0,
    ENGINE_STATE_ARMED,
    ENGINE_STATE_FIRING,
    ENGINE_STATE_SHUTDOWN
} EngineState_t;

void Engine_Init(void);
void Engine_UpdateSensorData(float temperature, uint8_t fault);
void Engine_ProcessControlLoop(void);
void Engine_SafetyCheck(void);
void Engine_RequestShutdown(void);
void Engine_HandleCommand(uint8_t command);
EngineState_t Engine_GetState(void);

/* New: Helper to print current state (for better visibility) */
const char* Engine_GetStateName(EngineState_t state);

#endif