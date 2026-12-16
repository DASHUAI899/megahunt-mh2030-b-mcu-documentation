cmake_minimum_required(VERSION 3.20)

# Load ARM GCC cross-compilation toolchain before project()
set(CMAKE_TOOLCHAIN_FILE "${CMAKE_CURRENT_SOURCE_DIR}/cmake/arm-none-eabi.cmake")

project(MH2030B_Template C ASM)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# SDK root (SDK RELEASE/)
get_filename_component(SDK_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/../.." ABSOLUTE)
get_filename_component(TEMPLATE_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/.." ABSOLUTE)

# MCU architecture flags (Cortex-M0)
set(MCU_FLAGS
    -mcpu=cortex-m0
    -mthumb
)

set(LINKER_SCRIPT "${SDK_ROOT}/Libraries/Device/MH2030B/Source/startup/gcc/mh2030b_flash.ld")

# Sources
file(GLOB FWLIB_SOURCES "${SDK_ROOT}/Libraries/MH2030B_Lib/src/*.c")

set(SOURCES
    "${TEMPLATE_ROOT}/src/main.c"
    "${TEMPLATE_ROOT}/src/mh2030b_it.c"
    "${SDK_ROOT}/BSP/bsp_delay.c"
    "${SDK_ROOT}/Libraries/Device/MH2030B/Source/system_mh2030b.c"
    "${SDK_ROOT}/Libraries/Device/MH2030B/Source/startup/gcc/startup_mh2030b.s"
    ${FWLIB_SOURCES}
)

add_executable(${PROJECT_NAME}.elf ${SOURCES})

target_include_directories(${PROJECT_NAME}.elf PRIVATE
    "${TEMPLATE_ROOT}/inc"
    "${SDK_ROOT}/BSP"
    "${SDK_ROOT}/Libraries/CMSIS/Include"
    "${SDK_ROOT}/Libraries/Device/MH2030B/Include"
    "${SDK_ROOT}/Libraries/MH2030B_Lib/inc"
)

target_compile_definitions(${PROJECT_NAME}.elf PRIVATE
    MH2030B_USE_STDPERIPH
    ARM_MATH_CM0
)

target_compile_options(${PROJECT_NAME}.elf PRIVATE
    ${MCU_FLAGS}
    -Wall
    -Wextra
    -fdata-sections
    -ffunction-sections
    "$<$<CONFIG:Debug>:-Og;-g3>"
    $<$<CONFIG:Release>:-O2>
)

set_property(TARGET ${PROJECT_NAME}.elf APPEND PROPERTY LINK_DEPENDS "${LINKER_SCRIPT}")

target_link_options(${PROJECT_NAME}.elf PRIVATE
    ${MCU_FLAGS}
    -T${LINKER_SCRIPT}
    --specs=nano.specs
    --specs=nosys.specs
    -u _printf_float
    -Wl,-Map=${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}.map,--cref
    -Wl,--gc-sections
    -Wl,--print-memory-usage
)

target_link_libraries(${PROJECT_NAME}.elf PRIVATE c m nosys)

# Generate .hex, .bin and print size after build
add_custom_command(TARGET ${PROJECT_NAME}.elf POST_BUILD
    COMMAND ${CMAKE_OBJCOPY} -O ihex   $<TARGET_FILE:${PROJECT_NAME}.elf> ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}.hex
    COMMAND ${CMAKE_OBJCOPY} -O binary $<TARGET_FILE:${PROJECT_NAME}.elf> ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}.bin
    COMMAND ${CMAKE_SIZE}              $<TARGET_FILE:${PROJECT_NAME}.elf>
    COMMENT "Generating HEX/BIN and printing size..."
)
