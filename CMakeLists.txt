cmake_minimum_required(VERSION 4.3)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(PICO_NO_GC_SECTIONS ON)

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
        firmware/main.c
        firmware/graphics/graphics.c
        firmware/lib/Adafruit-GFX/Adafruit_GFX.c
        )

add_subdirectory(firmware/hil)

add_subdirectory(apps/simple-dummy-app)
add_subdirectory(apps/testapp)

target_link_libraries(pico_tinker
        pico_tinker_hil
        )

if (NOT MSVC)
        target_link_libraries(pico_tinker
                m
                )
endif()

if (NOT PICO_TINKER_EMULATOR_BUILD)

add_custom_target(
        picotinklink_rust
        COMMAND cargo build --release
        WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/picotinklink
)

add_dependencies(pico_tinker picotinklink_rust)

add_subdirectory(firmware/hardware)

target_link_libraries(pico_tinker
        pico_tinker_hardware
        )

pico_enable_stdio_usb(pico_tinker 1)
pico_enable_stdio_uart(pico_tinker 0)

pico_add_extra_outputs(pico_tinker)

add_custom_command(TARGET pico_tinker POST_BUILD
        COMMAND ${CMAKE_CURRENT_SOURCE_DIR}/picotinklink/target/release/picotinklink pico_tinker.elf
        apps/simple-dummy-app/simple-dummy-app.elf
        apps/testapp/testapp.elf
        -o pico_tinker.uf2
)

else()

add_subdirectory(firmware/emulator)

target_link_libraries(pico_tinker
        pico_tinker_emulator
        )

set_property(TARGET pico_tinker PROPERTY ENABLE_EXPORTS ON)

endif()
