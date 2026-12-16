cmake_minimum_required(VERSION 4.2)

if (NOT PICO_TINKER_AUTO_LINK)
        set(CMAKE_C_STANDARD 11)
        set(CMAKE_CXX_STANDARD 17)
        set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

        if (CMAKE_COMMAND MATCHES ".*pico-sdk.*")
                set(PICO_TINKER_EMULATOR_BUILD_DEFAULT OFF)
        else()
                set(PICO_TINKER_EMULATOR_BUILD_DEFAULT ON)
        endif()

        option(PICO_TINKER_EMULATOR_BUILD
                "Build for emulator instead of hardware build"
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
        endif()
        project(media_controller C)
endif()

add_executable(media-controller
        main.c
        media_controller.c
        )

# hil.h / environment.h (plain path: pico_tinker_hil only exists in the root/auto-link build)
target_include_directories(media-controller PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../../firmware/hil)

if (NOT PICO_TINKER_EMULATOR_BUILD)
        target_link_options(media-controller PRIVATE -T ${CMAKE_CURRENT_SOURCE_DIR}/../app_link.ld -mno-pic-data-is-text-relative -mno-single-pic-base -static-pie -fpie -pie -Wl,-Bsymbolic)
        target_compile_options(media-controller PRIVATE -mno-pic-data-is-text-relative -mno-single-pic-base)
endif()

target_link_options(media-controller PRIVATE -shared -fPIC)

set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -fPIC")

