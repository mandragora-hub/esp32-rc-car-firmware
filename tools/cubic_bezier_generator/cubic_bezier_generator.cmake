
SET (SRC "${CMAKE_CURRENT_LIST_DIR}/main.c")
SET (PROGRAM_NAME "bezier_curve_generator")
SET (BIN "${CMAKE_BINARY_DIR}/host-tools/${PROGRAM_NAME}")

SET(GENERATED_DIR "${CMAKE_BINARY_DIR}/generated")
SET(GENERATED_HEADER "${GENERATED_DIR}/bezier_wave_table.h")

find_program(HOST_CC NAMES cc gcc clang REQUIRED)

add_custom_command(
    OUTPUT "${BIN}"

    COMMAND ${CMAKE_COMMAND} -E make_directory
            "${CMAKE_BINARY_DIR}/host-tools"

    COMMAND ${HOST_CC}
            -std=gnu23
            -Wall
            -Wextra
            "${SRC}"
            -o "${BIN}"

    DEPENDS "${SRC}"
		COMMENT "Building Bezier generator..."
    VERBATIM
)

add_custom_target(compile_bezier_generator
	DEPENDS "${BIN}"
)

add_custom_command(
    OUTPUT "${GENERATED_HEADER}"

    COMMAND ${CMAKE_COMMAND} -E make_directory
            "${GENERATED_DIR}"
    COMMAND "${BIN}" -o "${GENERATED_HEADER}"
    DEPENDS "${BIN}"
		COMMENT "Generating Bezier waveform table..."
    VERBATIM
)

add_custom_target(generate_bezier_table
    DEPENDS "${GENERATED_HEADER}"
)
