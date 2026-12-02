#
# Compile one WDC C source file.
#
# Usage:
#   wdc_compile_c(source_file output_variable)
#
function(wdc_compile_c SOURCE_FILE OUTPUT_VARIABLE)

    get_filename_component(FILE_NAME ${SOURCE_FILE} NAME_WE)

    set(OUTPUT_OBJECT
        "${OBJECT_DIR}/${FILE_NAME}.obj"
    )

    set(TEMP_OBJECT
        "${SRC_DIR}/${FILE_NAME}.obj"
    )

    set(TEMP_LISTING
        "${SRC_DIR}/${FILE_NAME}.lst"
    )

    set(OUTPUT_LISTING
        "${CMAKE_CURRENT_BINARY_DIR}/listings/${FILE_NAME}.lst"
    )

    add_custom_command(
        OUTPUT ${OUTPUT_OBJECT}

        COMMAND
            ${WDC_CC}
            ${C_FLAGS}
            -I${INCLUDE_DIR}
            ${SOURCE_FILE}

        COMMAND
            ${CMAKE_COMMAND} -E copy
            ${TEMP_OBJECT}
            ${OUTPUT_OBJECT}

        COMMAND
            ${CMAKE_COMMAND} -E rm -f
            ${TEMP_OBJECT}

        COMMAND
            "${CMAKE_COMMAND}" -E copy_if_different
            "${TEMP_LISTING}"
            "${OUTPUT_LISTING}"

        COMMAND
            "${CMAKE_COMMAND}" -E rm -f
            "${TEMP_LISTING}"

        DEPENDS
            ${SOURCE_FILE}
            ${HEADER_FILES}

        WORKING_DIRECTORY
            ${SRC_DIR}

        COMMENT
            "Compiling ${FILE_NAME}.c"

        VERBATIM
    )

    set(
        ${OUTPUT_VARIABLE}
        ${OUTPUT_OBJECT}
        PARENT_SCOPE
    )

endfunction()