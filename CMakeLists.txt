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

if (NOT PICO_TINKER_EMULATOR_BUILD)

        set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -T ../app_link.ld -Wl,--dynamic-list ../system-functions -Wl,--wrap=malloc -Wl,--wrap=free -Wl,--wrap=_malloc_r -Wl,--wrap=_free_r")
        set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -mno-pic-data-is-text-relative -mno-single-pic-base -Wl,--unresolved-symbols=ignore-in-object-files -Wl,--dynamic-linker") # -Wl,-r

endif()

# Welcome in C hell :)
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} --static-pie -fPIC -fpie -pie")


add_executable(bad_apple
        main.c
         minlzma/minlzlib/inputbuf.c minlzma/minlzlib/dictbuf.c minlzma/minlzlib/lzma2dec.c minlzma/minlzlib/lzmadec.c minlzma/minlzlib/rangedec.c minlzma/minlzlib/xzcrc.c minlzma/minlzlib/xzstream.c
        )
