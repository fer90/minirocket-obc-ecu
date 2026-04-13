// Common/can_protocol.h
#ifndef CAN_PROTOCOL_H
#define CAN_PROTOCOL_H

#include <stdint.h>

#define CAN_BUS_SPEED_1MBPS

// CAN Message IDs (standard 11-bit)
#define CAN_ID_ECU_TELEMETRY    0x120
#define CAN_ID_OBC_COMMAND      0x220
#define CAN_ID_HEARTBEAT        0x700

// Commands from OBC to ECU
typedef enum {
    CMD_ARM          = 0x01,
    CMD_FIRE         = 0x02,
    CMD_SHUTDOWN     = 0x03,
    CMD_GET_STATUS   = 0x04
} OBC_Command_t;

// Data structure sent by the ECU
typedef struct __attribute__((packed)) {
    float    temperature_C;     // Temperature from the thermocouple
    uint16_t pressure_bar;      // Pressure example
    uint8_t  fault_code;        // Faults of the MAX31856
    uint8_t  status;            // Motor status (0=Idle, 1=Armed, 2=Firing)
} ECU_Telemetry_t;

// Command structure from OBC
typedef struct __attribute__((packed)) {
    uint8_t command;
    uint8_t reserved[7];
} OBC_Command_t;

#endif