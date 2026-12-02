cmake_minimum_required(VERSION 3.20)

project(W65C02_BIOS NONE)

message(STATUS "W65C02 BIOS Project Loaded")
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

#
# Project directories
#
set(SRC_DIR     "${CMAKE_CURRENT_SOURCE_DIR}/src")
set(INCLUDE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/include")
set(ASM_DIR     "${CMAKE_CURRENT_SOURCE_DIR}/asm")
set(OBJECT_DIR  "${CMAKE_CURRENT_BINARY_DIR}/obj")

file(MAKE_DIRECTORY "${OBJECT_DIR}")

message(STATUS "Source Directory  : ${SRC_DIR}")
message(STATUS "Include Directory : ${INCLUDE_DIR}")
message(STATUS "Assembly Directory: ${ASM_DIR}")
message(STATUS "Object Directory  : ${OBJECT_DIR}")

set(LISTING_DIR "${CMAKE_CURRENT_BINARY_DIR}/listings")
file(MAKE_DIRECTORY "${LISTING_DIR}")

#
# Automatically locate source and header files
#
file(GLOB C_SOURCES CONFIGURE_DEPENDS
    "${SRC_DIR}/*.c"
)

file(GLOB HEADER_FILES CONFIGURE_DEPENDS
    "${INCLUDE_DIR}/*.h"
)

message(STATUS "C source files: ${C_SOURCES}")
message(STATUS "Header files  : ${HEADER_FILES}")

set(ROM_START 8000)
set(RAM_START 0200)

#
# Locate WDC 65C02 development tools
#
find_program(WDC_CC
    NAMES WDC02CC WDC02CC.exe
    REQUIRED
)

find_program(WDC_ASM
    NAMES WDC02AS WDC02AS.exe
    REQUIRED
)

find_program(WDC_LINKER
    NAMES WDCLN WDCLN.exe
    REQUIRED
)

message(STATUS "WDC C Compiler : ${WDC_CC}")
message(STATUS "WDC Assembler  : ${WDC_ASM}")
message(STATUS "WDC Linker     : ${WDC_LINKER}")

find_program(WDC_SYM
    NAMES WDCSYM WDCSYM.exe
    REQUIRED
)

find_program(WDC_OBJ
    NAMES WDCOBJ WDCOBJ.exe
    REQUIRED
)

find_program(WDC_DEBUGGER
    NAMES WDCDB WDCDB.exe
    REQUIRED
)

message(STATUS "WDC Symbol Tool : ${WDC_SYM}")
message(STATUS "WDC Object Tool : ${WDC_OBJ}")
message(STATUS "WDC Debugger    : ${WDC_DEBUGGER}")
#
# WDC compiler options
#
set(C_FLAGS
    -bs
    -lw
    -mu
    -DUSING_02
)

message(STATUS "C compiler flags: ${C_FLAGS}")

#
# Load reusable WDC compiler functions
#
include(
    "${CMAKE_CURRENT_SOURCE_DIR}/cmake/WDCCompiler.cmake"
)

include(
    "${CMAKE_CURRENT_SOURCE_DIR}/cmake/WDCAssembler.cmake"
)

include(
    "${CMAKE_CURRENT_SOURCE_DIR}/cmake/WDCLinker.cmake"
)

#
# Compile all C source files
#

foreach(SOURCE_FILE ${C_SOURCES})

    wdc_compile_c(
        "${SOURCE_FILE}"
        GENERATED_OBJECT
    )

    list(APPEND C_OBJECTS
        "${GENERATED_OBJECT}"
    )

endforeach()

#
# Build target for all C source files
#
add_custom_target(
    compile_c_files
    ALL
    DEPENDS ${C_OBJECTS}
)

#
# Assembly support.
#
#
# WDC assembler options
#
set(ASM_FLAGS
    -g
    -l
    -DUSING_02
)

message(STATUS "Assembler flags: ${ASM_FLAGS}")
#
# Automatically locate assembly source files
#
file(GLOB ASM_SOURCES CONFIGURE_DEPENDS
    "${ASM_DIR}/*.asm"
)

message(STATUS "Assembly source files: ${ASM_SOURCES}")

#
# Assemble all assembly source files
#
foreach(SOURCE_FILE ${ASM_SOURCES})

    wdc_compile_asm(
        "${SOURCE_FILE}"
        GENERATED_ASM_OBJECT
    )

    list(APPEND ASM_OBJECTS
        "${GENERATED_ASM_OBJECT}"
    )

endforeach()

#
# Build target for all assembly files
#
add_custom_target(
    compile_asm_files
    ALL
    DEPENDS ${ASM_OBJECTS}
)
#
# Combine all object files
#
set(ALL_OBJECTS
    ${C_OBJECTS}
    ${ASM_OBJECTS}
)

message(STATUS "Object files:")
foreach(FILE ${ALL_OBJECTS})
    message(STATUS "    ${FILE}")
endforeach()

set(PROJECT_OUTPUT CPU_Board_BIOS)

#
# Link the object files into the final BIOS image
#
wdc_link(
    ${PROJECT_OUTPUT}
    "${ALL_OBJECTS}"
)
