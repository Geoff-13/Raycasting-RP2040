# Generated Cmake Pico project file

cmake_minimum_required(VERSION 3.13)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Initialise pico_sdk from installed location
# (note this can come from environment, CMake cache etc)

# == DO NOT EDIT THE FOLLOWING LINES for the Raspberry Pi Pico VS Code Extension to work ==
if(WIN32)
    set(USERHOME $ENV{USERPROFILE})
else()
    set(USERHOME $ENV{HOME})
endif()
set(sdkVersion 2.2.0)
set(toolchainVersion 14_2_Rel1)
set(picotoolVersion 2.2.0)
set(picoVscode ${USERHOME}/.pico-sdk/cmake/pico-vscode.cmake)
if (EXISTS ${picoVscode})
    include(${picoVscode})
endif()
# ====================================================================================
set(PICO_BOARD pico CACHE STRING "Board type")

# Pull in Raspberry Pi Pico SDK (must be before project)
include(pico_sdk_import.cmake)

project(Raycast_v10 C CXX ASM)

# Initialise the Raspberry Pi Pico SDK
pico_sdk_init()

# Add executable. Default name is the project name
add_executable(Raycast_v10
        main.c
        drawing.c
        dual_core.c
        map.c
        player.c
        ray.c
        sprite.c
        texture.c
        wall.c
        project.h

        fix_math/fix_math.h

        fix_math/fix_abs.s
        fix_math/fix_div.c
        fix_math/fix_div_a.s
        fix_math/fix_mul.s
        fix_math/fix_mul_sml.s
        fix_math/fix_root.s
        fix_math/fix_sin.s
        fix_math/fix_sqr.s
        fix_math/fix_trig.c

        drivers/drivers.h
        drivers/driver-defines.h

        drivers/font-5x10.c
        drivers/font-8x10.c
        drivers/keyboard.c
        drivers/lcd.c
        drivers/picocalc.c
        drivers/southbridge.c
        drivers/terminal.c
        )

pico_set_program_name(Raycast_v10 "Raycast_v10")
pico_set_program_version(Raycast_v10 "1.0")

# Have the SPI clock refererence the system clock, rather than a 48 MHz clock
add_compile_definitions(PICO_CLOCK_ADJUST_PERI_CLOCK_WITH_SYS_CLOCK=1)

# Modify the below lines to enable/disable output over UART/USB (0 is disabled)
pico_enable_stdio_uart(Raycast_v10 0)
pico_enable_stdio_usb(Raycast_v10 0)

# Turn on all warnings
target_compile_options(Raycast_v10 PRIVATE -Wall -Werror)

# Add the standard library to the build
target_link_libraries(Raycast_v10
        pico_stdlib)

# Add the standard include files to the build
target_include_directories(Raycast_v10 PRIVATE ${CMAKE_CURRENT_LIST_DIR})

# Add any user requested libraries
target_link_libraries(Raycast_v10
        pico_stdlib
        pico_printf
        pico_float
        pico_multicore
        pico_time
        hardware_gpio
        hardware_i2c
        hardware_spi
        hardware_pio
        hardware_clocks
        hardware_divider
        )

pico_add_extra_outputs(Raycast_v10)

