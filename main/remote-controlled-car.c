#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_log.h"
#include "driver/ledc.h"
#include "esp_littlefs.h"

#include "motor.h"
#include "motor_driver.h"
#include "car_motor_controller.h"

#include "connectivity_manager.h"
#include "rc_websocket_control.h"

#define WEB_PAGE_MOUNT_POINT_IN_FS CONFIG_WEB_PAGE_MOUNT_POINT_IN_FS
#define DEPLOY_WEB_BASED_CONTROL CONFIG_DEPLOY_WEB_BASED_CONTROL

static const char *TAG = "app_main";

QueueHandle_t rc_websocket_control_queue;

static car_motor_controller_t car;
extern void car_motor_controller_update_task(void *pvParameters);

esp_err_t init_fs(void) {
#if DEPLOY_WEB_BASED_CONTROL
	esp_vfs_littlefs_conf_t conf = {
		.base_path = WEB_PAGE_MOUNT_POINT_IN_FS,
		.partition_label = "www",
		.format_if_mount_failed = true,
	};
	esp_err_t ret = esp_vfs_littlefs_register(&conf);

	if (ret != ESP_OK) {
		if (ret == ESP_FAIL) {
			ESP_LOGE(TAG, "Failed to mount or format filesystem");
		} else if (ret == ESP_ERR_NOT_FOUND) {
			ESP_LOGE(TAG, "Failed to find LittleFS partition");
		} else {
			ESP_LOGE(TAG, "Failed to initialize LittleFS (%s)", esp_err_to_name(ret));
		}
		return ESP_FAIL;
	}

	size_t total = 0, used = 0;
	ret = esp_littlefs_info(conf.partition_label, &total, &used);
	if (ret != ESP_OK) {
		ESP_LOGE(TAG, "Failed to get LittleFS partition information (%s)", esp_err_to_name(ret));
		esp_littlefs_format(conf.partition_label);
	} else {
		ESP_LOGI(TAG, "Partition size: total: %d, used: %d", total, used);
	}
#endif // DEPLOY_WEB_BASED_CONTROL
	return ESP_OK;
}

void motor_control_task(void *pvParameters) {
	//car_motor_controller_t *car = (car_motor_controller_t *)pvParameters;
	rc_cmd_t cmd = {0, 0};

	while (1) {
		if (xQueueReceive(rc_websocket_control_queue, &cmd, pdMS_TO_TICKS(250)) == pdTRUE) {
			car_motor_controller_update_motors(&car, cmd.throttle, cmd.steering);
		} else {
			// FAILSAFE: No WebSocket packet received in 250ms -> Stop car
			car_motor_controller_update_motors(&car, 0, 0);
		}
	}
}

static void sweep_demo_task(void *pvParameters) {
	//car_motor_controller_t *car = (car_motor_controller_t *)pvParameters;

	for(;;) {
		// testing velocity change
		car_motor_controller_forward(&car, 70);
		vTaskDelay(5000 / portTICK_PERIOD_MS);

		car_motor_controller_forward(&car, 0);
		vTaskDelay(5000 / portTICK_PERIOD_MS);
		//

		// testing state change (should be smooth)
		car_motor_controller_forward(&car, 70);
		vTaskDelay(5000 / portTICK_PERIOD_MS);

		car_motor_controller_reverse(&car, 70);
		vTaskDelay(5000 / portTICK_PERIOD_MS);
		//

		car_motor_controller_stop(&car);
		vTaskDelay(5000 / portTICK_PERIOD_MS);

		car_motor_controller_reverse(&car, 70);
		vTaskDelay(5000 / portTICK_PERIOD_MS);

		car_motor_controller_short_brake(&car);
		vTaskDelay(2000 / portTICK_PERIOD_MS);

		car_motor_controller_turn_right(&car, 70);
		vTaskDelay(5000 / portTICK_PERIOD_MS);

		car_motor_controller_turn_left(&car, 70);
		vTaskDelay(5000 / portTICK_PERIOD_MS);

		car_motor_controller_standby(&car);
		vTaskDelay(5000 / portTICK_PERIOD_MS);

		// max speed
		car_motor_controller_forward(&car, 70);
		vTaskDelay(5000 / portTICK_PERIOD_MS);

		car_motor_controller_forward(&car, 100);
		vTaskDelay(3000 / portTICK_PERIOD_MS);

		car_motor_controller_forward(&car, 0);
		vTaskDelay(5000 / portTICK_PERIOD_MS);
	}
}

void app_main(void) {
	rc_websocket_control_queue = xQueueCreate(1, sizeof(rc_cmd_t));

	ESP_ERROR_CHECK(car_motor_controller_init(&car));

	ESP_LOGI(TAG, "Init car update routine");
	xTaskCreate(car_motor_controller_update_task, "car_motor_controller_update_task", 2048, &car, 10, NULL);
	xTaskCreate(motor_control_task, "motor_control_task", 2048, &car, 10, NULL);

	//ESP_LOGI(TAG, "Init sweep demo task");
	//xTaskCreate(sweep_demo_task, "sweep_demo_task", 2048, NULL, 10, NULL);

	ESP_ERROR_CHECK(init_fs()); // Init setup pages
	connectivity_manager_start(WEB_PAGE_MOUNT_POINT_IN_FS);
}
