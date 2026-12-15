cmake_minimum_required(VERSION 4.2)

# On Linux use system SDL by default
if (CMAKE_SYSTEM_NAME STREQUAL "Linux")
    set(PICO_TINKER_USE_SYSTEM_SDL_DEFAULT ON)
else()
    set(PICO_TINKER_USE_SYSTEM_SDL_DEFAULT OFF)
endif()

option(PICO_TINKER_USE_SYSTEM_SDL
        "Find SDL in system instead of building it from source"
        ${PICO_TINKER_USE_SYSTEM_SDL_DEFAULT})

if(PICO_TINKER_USE_SYSTEM_SDL)
        find_package(SDL3 REQUIRED CONFIG REQUIRED COMPONENTS SDL3-shared)
else()
        set(SDL_SHARED OFF)
        set(SDL_STATIC ON)
        set(SDL3IMAGE_AVIF OFF)

        include(FetchContent)
        FetchContent_Declare(
                SDL
                GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
                GIT_TAG origin/main
        )
        FetchContent_MakeAvailable(SDL)
endif()

if (WIN32)
  include(FetchContent)
  set(BUILD_SHARED_LIBS OFF)
  FetchContent_Declare(
        dlfcn-win32
        GIT_REPOSITORY https://github.com/dlfcn-win32/dlfcn-win32
        GIT_TAG origin/master
  )
  FetchContent_MakeAvailable(dlfcn-win32)
  set(CMAKE_DL_LIBS dl shlwapi)
endif ()

add_library(pico_tinker_emulator
        hil.c
        environment.c
        window.c
        render_texture.c
        debug_text.c
        )
target_link_libraries(pico_tinker_emulator PUBLIC
        pico_tinker_hil
        SDL3::SDL3
        ${CMAKE_DL_LIBS}
        )
