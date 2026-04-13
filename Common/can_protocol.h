/**
 * @file can_protocol.h
 * @brief Common CAN protocol definitions for Mini Rocket Simulator
 */

#ifndef CAN_PROTOCOL_H
#define CAN_PROTOCOL_H

#include <stdint.h>

#define CAN_ID_ECU_TELEMETRY    0x120
#define CAN_ID_OBC_COMMAND      0x220
#define CAN_ID_HEARTBEAT        0x700

/* Commands from OBC to ECU */
typedef enum {
    CMD_ARM         = 0x01,
    CMD_FIRE        = 0x02,
    CMD_SHUTDOWN    = 0x03,
    CMD_GET_STATUS  = 0x04
} OBC_Command_t;

/* Telemetry sent from ECU to OBC */
typedef struct __attribute__((packed)) {
    float    temperature_C;
    uint16_t pressure_bar;
    uint8_t  fault_code;
    uint8_t  status;           // 0=Idle, 1=Armed, 2=Firing, 3=Shutdown
} ECU_Telemetry_t;

#endif /* CAN_PROTOCOL_H */