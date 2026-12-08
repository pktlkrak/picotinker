cmake_minimum_required(VERSION 4.3)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if (CMAKE_COMMAND MATCHES ".*pico-sdk.*")
        set(PICO_TINKER_EMULATOR_BUILD_DEFAULT OFF)
else()
        set(PICO_TINKER_EMULATOR_BUILD_DEFAULT ON)
endif()

option(PICO_TINKER_EMULATOR_BUILD
        "Build emulator instead of hardware build"
        ${PICO_TINKER_EMULATOR_BUILD_DEFAULT})

if (NOT PICO_TINKER_EMULATOR_BUILD)

# == DO NOT EDIT THE FOLLOWING LINES for the Raspberry Pi Pico VS Code Extension to work ==
if(WIN32)
    set(USERHOME $ENV{USERPROFILE})
else()
    set(USERHOME $ENV{HOME})
endif()
set(sdkVersion 2.3.1)
set(toolchainVersion 15_2_Rel1)
set(picotoolVersion 2.3.1)
set(picoVscode ${USERHOME}/.pico-sdk/cmake/pico-vscode.cmake)
if (EXISTS ${picoVscode})
    include(${picoVscode})
endif()
# ====================================================================================

        set(PICO_BOARD pico2 CACHE STRING "Board type")

        include(pico_sdk_import.cmake)

        # Must be in this file for the project to be recognized by the VS Code Extension
        pico_sdk_init()

        project(pico_tinker C CXX ASM)
else()
        project(pico_tinker C)
endif()

add_executable(pico_tinker
        main.c
        graphics/graphics.c
        lib/Adafruit-GFX/Adafruit_GFX.c
        apps/tetris.c
        )

add_subdirectory(hil)

target_link_libraries(pico_tinker
        pico_tinker_hil
        )

if (NOT MSVC)
        target_link_libraries(pico_tinker
                m
                )
endif()

if (NOT PICO_TINKER_EMULATOR_BUILD)

add_subdirectory(hardware)

target_link_libraries(pico_tinker
        pico_tinker_hardware
        )

# MIDI controller app (USB MIDI via TinyUSB, hardware only)
target_sources(pico_tinker PRIVATE
        apps/midi_controller/midi_controller.c
        apps/midi_controller/usb_descriptors.c
        apps/midi_controller/midi_usb.c
        )
# so TinyUSB finds the app's tusb_config.h
target_include_directories(pico_tinker PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}/apps/midi_controller
        )
target_link_libraries(pico_tinker
        tinyusb_device
        )

pico_add_extra_outputs(pico_tinker)

else()

add_subdirectory(emulator)

target_link_libraries(pico_tinker
        pico_tinker_emulator
        )

endif()
