/**
 * @file ecu_tasks.h
 * @brief Task declarations for the Engine Control Unit Simulator
 */

#ifndef ECU_TASKS_H
#define ECU_TASKS_H

#include "FreeRTOS.h"
#include "task.h"

void vSensorAcquisitionTask(void *pvParameters);
void vEngineControlTask(void *pvParameters);
void vIntelligentOBCTask(void *pvParameters);

#endif