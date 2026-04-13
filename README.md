# MiniRocket ECU & OBC Simulator 🚀

This project simulates the Engine Control Unit (ECU) and On-Board Computer (OBC) of a mini rocket. It is designed to run locally using the **FreeRTOS POSIX** port, enabling rapid prototyping, testing, and development directly on Linux/host machines without needing the target hardware.

## Architecture Overview

The source structure mimics the dual-microcontroller setup of the rocket:
- **`OBC/` (Main Flight Computer)**: Acts as the master controller, issuing telemetry commands and driving the overall flight sequence.
- **`ECU/` (Engine Control Unit)**: Operates the rocket motor, reading simulated sensor data (temperature, pressure, faults), and handling the critical control loop.
- **`Common/`**: Contains cross-system definitions, such as the simulated CAN protocol identifiers and payload structures.

## Current Implementation Highlights

- **FreeRTOS POSIX Integration**: The `CMakeLists.txt` automatically fetches the FreeRTOS kernel (`v10.6.1`) and sets up a POSIX port build.
- **Simulated CAN Interface**: Inter-task communication replicating a real CAN bus using shared structs (`ECU_Telemetry_t`) and IDs.
- **Engine State Machine**: A robust safety-critical state machine handling transitions from `IDLE` -> `ARMED` -> `FIRING` -> `SHUTDOWN`.
- **Concurrent Execution**: Multi-tasking environment featuring separate tasks for `SensorAcquisition`, `EngineControl`, and the `OBCSimulator` sequencer.

## Building & Running

Ensure you have CMake and a C compiler installed.

```bash
mkdir -p build && cd build
cmake ..
make
./minirocket_ecu_sim
```

Upon running, you'll see the OBC simulator issuing commands (`CMD_ARM`, `CMD_FIRE`, `CMD_SHUTDOWN`) while the ECU reacts concurrently, modifying simulated telemetry data and enforcing thermal safety checks!
