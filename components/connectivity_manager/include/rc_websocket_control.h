#ifndef RC_WEBSOCKET_CONTROL_H
#define RC_WEBSOCKET_CONTROL_H

#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"

typedef struct {
	int8_t throttle; // -100 to 100
	int8_t steering; // -100 to 100
} rc_cmd_t;

extern QueueHandle_t rc_websocket_control_queue;

#endif  // RC_WEBSOCKET_CONTROL_H
