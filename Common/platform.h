/**
 * @file platform.h
 * @brief Platform abstraction layer (Simulator vs Real STM32 Hardware)
 */

#ifndef PLATFORM_H
#define PLATFORM_H

/* Change this to 0 when porting to real STM32 */
#define PLATFORM_SIMULATOR    1

#if PLATFORM_SIMULATOR

    /* Running on Linux/macOS/Windows with FreeRTOS POSIX */
    #include "FreeRTOS.h"
    #include "task.h"

    #define PLATFORM_DELAY_MS(x)    vTaskDelay(pdMS_TO_TICKS(x))
    #define PLATFORM_PRINTF(...)    printf(__VA_ARGS__)

#else

    /* Real STM32 hardware (using STM32 HAL + CMSIS-RTOS v2) */
    #include "cmsis_os2.h"

    #define PLATFORM_DELAY_MS(x)    osDelay(x)
    #define PLATFORM_PRINTF(...)    /* TODO: replace with UART or ITM later */

#endif

#endif /* PLATFORM_H */