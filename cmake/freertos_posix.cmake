# cmake/freertos_posix.cmake
include(FetchContent)

FetchContent_Declare(
    freertos_kernel
    GIT_REPOSITORY https://github.com/FreeRTOS/FreeRTOS-Kernel.git
    GIT_TAG        V10.6.1
)

FetchContent_MakeAvailable(freertos_kernel)

# POSIX port files
set(FREERTOS_PORT_DIR ${freertos_kernel_SOURCE_DIR}/portable/ThirdParty/GCC/Posix)

target_sources(freertos_kernel PRIVATE
    ${FREERTOS_PORT_DIR}/port.c
    ${FREERTOS_PORT_DIR}/portmacro.h
)

target_include_directories(freertos_kernel PUBLIC
    ${FREERTOS_PORT_DIR}
    ${freertos_kernel_SOURCE_DIR}/include
)

# Include directories for the whole project
set(FREERTOS_INCLUDE_DIRS
    ${freertos_kernel_SOURCE_DIR}/include
    ${FREERTOS_PORT_DIR}
    PARENT_SCOPE
)