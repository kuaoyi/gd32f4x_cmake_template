cmake_minimum_required(VERSION 3.16)
project(gd32f4 C ASM)

# ============================================================
# MCU Selection — change these to switch target chip
# ============================================================
# Supported: GD32F405 GD32F407 GD32F425 GD32F427 GD32F450 GD32F470
set(GD32_MCU          GD32F407)
# Startup file (relative to Src/startup/)
set(GD32_STARTUP      startup_gd32f407_427.S)
# Linker script (relative to project root)
set(GD32_LINKER       gd32f405_407_xE_flash.ld)

# ============================================================
# MCU Compiler Flags
# ============================================================
set(MCU_FLAGS
    -mcpu=cortex-m4
    -mthumb
    -mfloat-abi=hard
    -mfpu=fpv4-sp-d16
)

set(COMMON_FLAGS
    ${MCU_FLAGS}
    -ffunction-sections
    -fdata-sections
    -funsigned-char
    -Wall
)

add_compile_options(${COMMON_FLAGS})
add_compile_definitions(${GD32_MCU})

# Debug flags
set(CMAKE_C_FLAGS_DEBUG   "-Og -g" CACHE STRING "" FORCE)
set(CMAKE_ASM_FLAGS_DEBUG "-g"   CACHE STRING "" FORCE)

# Release flags
set(CMAKE_C_FLAGS_RELEASE   "-O2" CACHE STRING "" FORCE)
set(CMAKE_ASM_FLAGS_RELEASE ""    CACHE STRING "" FORCE)

if(CMAKE_BUILD_TYPE MATCHES "Debug")
    set(CMAKE_C_FLAGS   "${CMAKE_C_FLAGS} -Og -g3"   CACHE STRING "" FORCE)
    set(CMAKE_ASM_FLAGS "${CMAKE_ASM_FLAGS} -g3"     CACHE STRING "" FORCE)
    set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} " CACHE STRING "" FORCE)
endif()

# ============================================================
# C Standard
# ============================================================
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

# ============================================================
# Include Directories
# ============================================================
set(INCLUDE_DIRS
    ${CMAKE_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/Inc
    ${CMAKE_SOURCE_DIR}/Driver/GD32F4xx_standard_peripheral/Include
    ${CMAKE_SOURCE_DIR}/Driver/CMSIS
    ${CMAKE_SOURCE_DIR}/Driver/CMSIS/GD/GD32F4xx/Include
)

# ============================================================
# Linker Options
# ============================================================
add_link_options(
    ${MCU_FLAGS}
    -Wl,--gc-sections
    -Wl,--print-memory-usage
    --specs=nano.specs
    --specs=nosys.specs
)

set(LINKER_SCRIPT ${CMAKE_SOURCE_DIR}/${GD32_LINKER})

# ============================================================
# Source Files
# ============================================================

# Application sources
set(APP_SOURCES
    Src/main.c
    Src/systick.c
    Src/gd32f4xx_it.c
    Src/syscalls.c
)

# Startup file (select from Src/startup/)
set(STARTUP_SOURCE
    Src/startup/${GD32_STARTUP}
)

# CMSIS system source
set(CMSIS_SOURCES
    Driver/CMSIS/GD/GD32F4xx/Source/system_gd32f4xx.c
)

# GD32F4xx standard peripheral driver sources
file(GLOB PERIPH_SOURCES
    Driver/GD32F4xx_standard_peripheral/Source/gd32f4xx_*.c
)

# ============================================================
# Executable Target
# ============================================================
add_executable(${PROJECT_NAME}.elf
    ${APP_SOURCES}
    ${STARTUP_SOURCE}
    ${CMSIS_SOURCES}
    ${PERIPH_SOURCES}
)

target_include_directories(${PROJECT_NAME}.elf PRIVATE ${INCLUDE_DIRS})

target_link_options(${PROJECT_NAME}.elf PRIVATE
    -T${LINKER_SCRIPT}
)

# ============================================================
# Post-build: generate .hex and .bin
# ============================================================
add_custom_command(TARGET ${PROJECT_NAME}.elf POST_BUILD
    COMMAND ${CMAKE_OBJCOPY} -O ihex $<TARGET_FILE:${PROJECT_NAME}.elf> ${CMAKE_BINARY_DIR}/${PROJECT_NAME}.hex
    COMMAND ${CMAKE_OBJCOPY} -O binary $<TARGET_FILE:${PROJECT_NAME}.elf> ${CMAKE_BINARY_DIR}/${PROJECT_NAME}.bin
    COMMENT "Generating .hex and .bin"
)

# ============================================================
# Flash target (via OpenOCD)
# ============================================================
add_custom_target(flash
    COMMAND openocd -f ${CMAKE_SOURCE_DIR}/openocd.cfg
            -c "program ${CMAKE_BINARY_DIR}/${PROJECT_NAME}.elf verify"
            -c "reset run" -c exit
    DEPENDS ${PROJECT_NAME}.elf
    COMMENT "Flashing ${PROJECT_NAME}.elf"
)
