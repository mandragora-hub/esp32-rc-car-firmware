idf_component_register(SRCS "remote-controlled-car.c" "motor.c" "motor_driver.c" "car_motor_controller.c" "motion_profile.c"
										REQUIRES esp_driver_gpio esp_driver_ledc esp_timer
                    INCLUDE_DIRS ".")


# Include host generator configuration
include("${CMAKE_CURRENT_LIST_DIR}/../tools/cubic_bezier_generator/cubic_bezier_generator.cmake")

# Make firmware compilation depend on header generation
add_dependencies(${COMPONENT_LIB} generate_bezier_table)

# Add generated header directory
target_include_directories(${COMPONENT_LIB} PRIVATE
    "${GENERATED_DIR}"
)
