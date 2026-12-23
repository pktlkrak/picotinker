cmake_minimum_required(VERSION 4.3)

add_library(pico_tinker_hardware
        hil.c
        environment.c
        i2c.c
        display/st7789.c
        bmp180/bmp180/src/driver_bmp180.c
        bmp180/driver_bmp180_interface.c
        bmp180/bmp180.c
        )

target_include_directories(pico_tinker_hardware PUBLIC
        bmp180/bmp180/src)

target_link_libraries(pico_tinker_hardware PUBLIC
        pico_stdlib
        pico_tinker_hil
        hardware_spi
        hardware_flash
        hardware_adc
        hardware_dma
        hardware_i2c
        )
