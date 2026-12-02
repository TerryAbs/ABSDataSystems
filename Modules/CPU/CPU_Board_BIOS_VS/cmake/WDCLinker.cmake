#
# Link all object files and generate the final BIOS files.
#
# Usage:
#   wdc_link(output_name object_list)
#
function(wdc_link OUTPUT_NAME OBJECT_LIST)

    set(BIN_FILE
        "${CMAKE_CURRENT_BINARY_DIR}/${OUTPUT_NAME}.bin"
    )

    set(S19_FILE
        "${CMAKE_CURRENT_BINARY_DIR}/${OUTPUT_NAME}.S19"
    )

    set(SYM_FILE
        "${CMAKE_CURRENT_BINARY_DIR}/${OUTPUT_NAME}.sym"
    )

    set(SYMBOLS_TEXT_FILE
        "${CMAKE_CURRENT_BINARY_DIR}/symbols.dbg"
    )

    set(OBJECTS_TEXT_FILE
        "${CMAKE_CURRENT_BINARY_DIR}/objects.txt"
    )

    #
    # Link the binary and Motorola S-record files.
    #
    add_custom_command(
        OUTPUT
            "${BIN_FILE}"
            "${S19_FILE}"

        BYPRODUCTS
            "${SYM_FILE}"

        COMMAND
            "${WDC_LINKER}"
            -c8000
            -d200
            -sz
            -g
            -t
            -o
            "${BIN_FILE}"
            ${OBJECT_LIST}
            -hz
            -lc

        COMMAND
            "${WDC_LINKER}"
            -c8000
            -d200
            -sz
            -g
            -t
            -o
            "${S19_FILE}"
            ${OBJECT_LIST}
            -hm19
            -lc

        DEPENDS
            ${OBJECT_LIST}

        WORKING_DIRECTORY
            "${CMAKE_CURRENT_BINARY_DIR}"

        COMMENT
            "Linking ${OUTPUT_NAME}.bin and ${OUTPUT_NAME}.S19"

        VERBATIM
    )

    #
# Equivalent to:
# WDCSYM -A -L CPU_Board_BIOS.sym > symbols.txt
#
add_custom_command(
    OUTPUT
        "${SYMBOLS_TEXT_FILE}"

    COMMAND
        powershell.exe
        -NoProfile
        -Command
        "& '${WDC_SYM}' -A -L '${SYM_FILE}' | Out-File -FilePath '${SYMBOLS_TEXT_FILE}' -Encoding ascii"

    DEPENDS
        "${BIN_FILE}"
        "${SYM_FILE}"

    WORKING_DIRECTORY
        "${CMAKE_CURRENT_BINARY_DIR}"

    COMMENT
        "Generating symbols.txt"

    VERBATIM
)

#
# Equivalent to:
# WDCOBJ main > objects.txt
#
add_custom_command(
    OUTPUT
        "${OBJECTS_TEXT_FILE}"

    COMMAND
        powershell.exe
        -NoProfile
        -Command
        "& '${WDC_OBJ}' 'main' | Out-File -FilePath '${OBJECTS_TEXT_FILE}' -Encoding ascii"

    DEPENDS
        "${BIN_FILE}"
        "${OBJECT_DIR}/main.obj"

    WORKING_DIRECTORY
        "${OBJECT_DIR}"

    COMMENT
        "Generating objects.txt"

    VERBATIM
)

    #
    # Normal build target.
    #
    add_custom_target(
        link_bios
        ALL

        DEPENDS
            "${BIN_FILE}"
            "${S19_FILE}"
            "${SYMBOLS_TEXT_FILE}"
            "${OBJECTS_TEXT_FILE}"
    )

    #
    # Separate debugger target.
    #
    add_custom_target(
        debug_bios

        COMMAND
            "${WDC_DEBUGGER}"

        DEPENDS
            link_bios

        WORKING_DIRECTORY
            "${CMAKE_CURRENT_BINARY_DIR}"

        COMMENT
            "Launching WDC debugger"

        VERBATIM
    )

endfunction()