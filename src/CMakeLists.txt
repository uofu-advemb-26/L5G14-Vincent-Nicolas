set(TARGETS sleep task_delay timer gpio_interrupt)

foreach(TARGET IN LISTS TARGETS)
    add_executable(${TARGET}
        ${TARGET}.c
    )

    pico_set_program_name(${TARGET} "${TARGET}")
    pico_set_program_version(${TARGET} "0.1")

    # Modify the below lines to enable/disable output over UART/USB.
    # These are mutually exclusive, only set one.
    pico_enable_stdio_uart(${TARGET} 1)
    pico_enable_stdio_usb(${TARGET} 0)

    # Add the libraries to the build
    target_link_libraries(${TARGET} PRIVATE
        pico_stdlib
        pico_multicore
        pico_async_context_freertos
        FreeRTOS-Kernel-Heap4
    )

    # The CYW43 is the Wifi/Bluetooth module. If the board is set to pico_w, this
    # variable will be set and the wireless libraries added.
    if(PICO_CYW43_SUPPORTED)
        # For led support on pico_w
        target_link_libraries(${TARGET} PRIVATE
            pico_cyw43_arch_none
        )
    endif()

    # Another pico macro which generates the uf2 file in addition to the elf
    pico_add_extra_outputs(${TARGET})

    find_program(OPENOCD openocd)
    find_program(PICOTOOL picotool)

    add_custom_target(${TARGET}_flash ${PICOTOOL} load -f $<TARGET_FILE:${TARGET}> DEPENDS ${TARGET})
    #add_custom_target(openocd_flash ${OPENOCD} -s ${OPENOCD_PATH} -f interface/cmsis-dap.cfg -f target/rp2040.cfg -c 'adapter speed 5000' -c program "$<TARGET_FILE:${TARGET}>" verify reset exit' DEPENDS ${TARGET})
endforeach()