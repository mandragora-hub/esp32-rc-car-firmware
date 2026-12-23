idf_component_register(SRCS "connectivity_manager.c" "rest_server.c"
										PRIV_REQUIRES esp_event nvs_flash esp_wifi esp_http_server esp_timer vfs
                    INCLUDE_DIRS "include")


