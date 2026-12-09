cmake_minimum_required(VERSION 4.3)

add_library(pico_tinker_hardware
        hil.c
        display/st7789.c
        )

target_link_libraries(pico_tinker_hardware PUBLIC
        pico_stdlib
        pico_tinker_hil
        hardware_spi
        hardware_dma
        hardware_pio
        hardware_clocks
        )  

pico_generate_pio_header(pico_tinker_hardware ${CMAKE_CURRENT_LIST_DIR}/ir/carrier.pio)
pico_generate_pio_header(pico_tinker_hardware ${CMAKE_CURRENT_LIST_DIR}/ir/protocol.pio)
