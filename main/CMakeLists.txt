idf_component_register(SRCS "remote-controlled-car.c" "motor.c" "motor_driver.c" "car_motor_controller.c" "motion_profile.c"
										REQUIRES esp_driver_gpio esp_driver_ledc esp_timer
                    INCLUDE_DIRS ".")


# Create partition with web assets
if(CONFIG_DEPLOY_WEB_BASED_CONTROL)
    set(WEB_SRC_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../web-controller")
    if(EXISTS ${WEB_SRC_DIR}/dist)
        littlefs_create_partition_image(www ${WEB_SRC_DIR}/dist FLASH_IN_PROJECT)
    else()
        message(FATAL_ERROR "'${WEB_SRC_DIR}/dist' doesn't exist. Please run 'pnpm build' under '${WEB_SRC_DIR}'")
    endif()
endif()


# Include host generator configuration
include("${CMAKE_CURRENT_LIST_DIR}/../tools/cubic_bezier_generator/cubic_bezier_generator.cmake")

# Make firmware compilation depend on header generation
add_dependencies(${COMPONENT_LIB} generate_bezier_table)

# Add generated header directory
target_include_directories(${COMPONENT_LIB} PRIVATE
    "${GENERATED_DIR}"
)
