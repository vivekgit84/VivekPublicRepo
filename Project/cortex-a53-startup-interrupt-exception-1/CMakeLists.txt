cmake_minimum_required(VERSION 3.20)

project(
    CortexA53Phase1
    LANGUAGES C CXX ASM
)

set(CMAKE_EXECUTABLE_SUFFIX ".elf")

enable_language(ASM)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

add_executable(
    kernel

    main.cpp

    startup/startup.S
    startup/vectors.S
    startup/exception_entry.S

    application/timer_handler.cpp

    arch/exception_manager.cpp
    arch/exception_handlers.cpp

    interrupts/interrupt_controller.cpp

    gic/gic_distributor.cpp
    gic/gic_cpu_interface.cpp
    gic/gic_driver.cpp
    timer/generic_timer.cpp
)

target_include_directories(
    kernel
    PRIVATE
    ${CMAKE_SOURCE_DIR}
)

target_compile_options(
    kernel
    PRIVATE

    -mcpu=cortex-a53
    -ffreestanding
    -nostdlib
)

target_link_options(
    kernel
    PRIVATE

    -nostdlib
    -nostartfiles

    -T${CMAKE_SOURCE_DIR}/startup/linker.ld
)