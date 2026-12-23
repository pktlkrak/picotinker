cmake_minimum_required(VERSION 4.2)

find_package(Git QUIET)
execute_process(COMMAND ${GIT_EXECUTABLE} submodule update --init --recursive
                WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
                RESULT_VARIABLE GIT_SUBMODULE_RESULT)
if(NOT GIT_SUBMODULE_RESULT EQUAL "0")
    message(WARNING "Could not download git submodules. Check git install and internet connection.")
endif()

# Select which applications to build
set(APPS tetris testapp sensors)

# Clear applications directory when reconfiguring
file(REMOVE_RECURSE ${CMAKE_CURRENT_SOURCE_DIR}/applications)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(PICO_NO_GC_SECTIONS ON)

# If you want to link everything manually, do not execute this root CMakeLists.txt. Build firmware/ and apps/... separately.
set(PICO_TINKER_AUTO_LINK ON)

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

        add_subdirectory(firmware)

        add_custom_target(
                picotinklink_rust
                COMMAND cargo build --release
                WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/picotinklink
        )
        add_dependencies(pico_tinker picotinklink_rust)

        set(mytarget_filename ${mytarget_basename}${mytarget_suffix})

        set(APP_ELVES "")
        foreach(app ${APPS})
                list(APPEND APP_ELVES apps/${app}/${app}.elf)
        endforeach()

        add_custom_command(
                OUTPUT final_file
                COMMAND ${CMAKE_CURRENT_SOURCE_DIR}/picotinklink/target/release/picotinklink firmware/pico_tinker.elf
                ${APP_ELVES}
                -o firmware/pico_tinker.uf2
                DEPENDS pico_tinker
        )

        add_custom_target(link_with_picotinklink ALL DEPENDS final_file)
else()
        project(pico_tinker C)

        set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/)
        add_subdirectory(firmware)

        set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/applications)
endif()

foreach(app ${APPS})
	add_subdirectory(apps/${app})
endforeach()
