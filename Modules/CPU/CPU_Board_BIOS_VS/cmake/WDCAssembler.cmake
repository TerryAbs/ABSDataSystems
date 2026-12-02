#
# Assemble one WDC assembly source file.
#
# Usage:
#   wdc_compile_asm(source_file output_variable)
#
function(wdc_compile_asm SOURCE_FILE OUTPUT_VARIABLE)

    get_filename_component(FILE_NAME "${SOURCE_FILE}" NAME_WE)

    set(OUTPUT_OBJECT
        "${OBJECT_DIR}/${FILE_NAME}.obj"
    )

    set(TEMP_OBJECT
        "${ASM_DIR}/${FILE_NAME}.obj"
    )

    set(TEMP_LISTING
       "${ASM_DIR}/${FILE_NAME}.lst"
    )   

    set(OUTPUT_LISTING
        "${CMAKE_CURRENT_BINARY_DIR}/${FILE_NAME}.lst"
    )

    add_custom_command(
        OUTPUT "${OUTPUT_OBJECT}"

        COMMAND
            "${WDC_ASM}"
            ${ASM_FLAGS}
            "${SOURCE_FILE}"

        COMMAND
            "${CMAKE_COMMAND}" -E copy_if_different
            "${TEMP_OBJECT}"
            "${OUTPUT_OBJECT}"

        COMMAND
            "${CMAKE_COMMAND}" -E rm -f
            "${TEMP_OBJECT}"
        COMMAND
            "${CMAKE_COMMAND}" -E copy_if_different
            "${TEMP_LISTING}"
            "${OUTPUT_LISTING}"

        COMMAND
            "${CMAKE_COMMAND}" -E rm -f
            "${TEMP_LISTING}"

        DEPENDS
            "${SOURCE_FILE}"

        WORKING_DIRECTORY
            "${ASM_DIR}"

        COMMENT
            "Assembling ${FILE_NAME}.asm"

        VERBATIM
    )

    set(
        ${OUTPUT_VARIABLE}
        "${OUTPUT_OBJECT}"
        PARENT_SCOPE
    )

endfunction()
