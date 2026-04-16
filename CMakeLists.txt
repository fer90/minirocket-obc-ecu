cmake_minimum_required(VERSION 3.22)
project(MiniRocket_Simulator LANGUAGES C)

# ================================================
# 1. First define the freertos_config target
# ================================================
add_library(freertos_config INTERFACE)

target_include_directories(freertos_config SYSTEM
    INTERFACE
        ${CMAKE_CURRENT_SOURCE_DIR}/ECU/include
)

target_compile_definitions(freertos_config
    INTERFACE
        projCOVERAGE_TEST=0
)

# ================================================
# 2. Now bring in FreeRTOS with the config
# ================================================
include(FetchContent)

FetchContent_Declare(
    freertos_kernel
    GIT_REPOSITORY https://github.com/FreeRTOS/FreeRTOS-Kernel.git
    GIT_TAG        V10.6.1
)

# Important: Pass the config target before making it available
set(FREERTOS_CONFIG_FILE_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/ECU/include 
    CACHE PATH "Path to FreeRTOSConfig.h" FORCE)

FetchContent_MakeAvailable(freertos_kernel)

# ================================================
# 3. Main executable
# ================================================
add_executable(minirocket_ecu_sim)

target_sources(minirocket_ecu_sim PRIVATE
    ECU/src/main.c
    ECU/src/ecu_tasks.c
    ECU/src/engine_control.c
    ECU/src/can_handler.c
    ECU/src/obc_intelligent.c
)

target_include_directories(minirocket_ecu_sim PRIVATE
    ECU/include
    Common
)

target_link_libraries(minirocket_ecu_sim PRIVATE
    freertos_kernel
    freertos_config
    pthread
)

target_compile_options(minirocket_ecu_sim PRIVATE
    -Wall
    -Wextra
    -O2
    -g3
)

message(STATUS "Mini Rocket ECU Simulator - Ready to build")