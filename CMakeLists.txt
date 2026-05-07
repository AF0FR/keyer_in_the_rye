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
set(picotoolVersion 2.2.0-a4)
set(picoVscode ${USERHOME}/.pico-sdk/cmake/pico-vscode.cmake)
if (EXISTS ${picoVscode})
    include(${picoVscode})
endif()
# ====================================================================================
set(PICO_BOARD pico CACHE STRING "Board type")

# Pull in Raspberry Pi Pico SDK (must be before project)
include(pico_sdk_import.cmake)

project(keyer_in_the_rye C CXX ASM)

# Initialise the Raspberry Pi Pico SDK
pico_sdk_init()

# Add executable. Default name is the project name, version 0.1

add_executable(keyer_in_the_rye
    src/main.c
    src/keyer.c
    src/keyer_hw.c
    src/morse.c
    src/bootsel_button.c
    src/serial_input.c
)

pico_set_program_name(keyer_in_the_rye "keyer_in_the_rye")
pico_set_program_version(keyer_in_the_rye "0.1")

# Modify the below lines to enable/disable output over UART/USB
pico_enable_stdio_uart(keyer_in_the_rye 0)
pico_enable_stdio_usb(keyer_in_the_rye 1)

# Add the standard library to the build
target_link_libraries(keyer_in_the_rye
    pico_stdlib
    hardware_pwm
    hardware_sync
)

# Add the standard include files to the build
target_include_directories(keyer_in_the_rye PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/include
)

pico_enable_stdio_usb(keyer_in_the_rye 1)
pico_enable_stdio_uart(keyer_in_the_rye 0)

pico_add_extra_outputs(keyer_in_the_rye)

