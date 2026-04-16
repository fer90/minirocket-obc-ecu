/**
 * @file can_handler.h
 * @brief Simulated CAN communication interface
 */

#ifndef CAN_HANDLER_H
#define CAN_HANDLER_H

#include <stdint.h>

/* Send telemetry from ECU to OBC (simulated) */
void CAN_SendTelemetry(float temperature, uint8_t fault);

/* Receive command from OBC (simulated) */
void CAN_ReceiveCommand(uint8_t command);

/* Process telemetry on the OBC side */
void OBC_ProcessTelemetry(float temperature, uint8_t fault, uint8_t status);

#endif /* CAN_HANDLER_H */