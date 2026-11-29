cmake_minimum_required(VERSION 4.3)

# Welcome in C hell :)
add_executable(testapp
        main.c
        )
target_link_options(testapp PRIVATE -shared -fPIC)

if (NOT PICO_TINKER_EMULATOR_BUILD)
        target_link_options(testapp PRIVATE -T ${CMAKE_CURRENT_SOURCE_DIR}/../app_link.ld -mno-pic-data-is-text-relative -mno-single-pic-base)
endif()
