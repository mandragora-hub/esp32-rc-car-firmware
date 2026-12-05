#include "motion_profile.h"

#include "esp_timer.h"
#include "esp_log.h"

#include "bezier_wave_table.h"

static const char *TAG = "motion_profile";

static int64_t get_esp_uptime_ms() {
	int64_t uptime_us = esp_timer_get_time();
	int64_t uptime_ms = uptime_us / 1000;
	return uptime_ms;
}

static float bezier_lookup(const float *transitions, float x) { // linear interpolation
	float pos = (BEZIER_TABLE_SIZE - 1) * x;
	int index = (int)pos;

	if (index >= (BEZIER_TABLE_SIZE - 1)) return transitions[index];

	float fraction = pos - index;
	return transitions[index] + (transitions[index + 1] - transitions[index]) * fraction;
}

esp_err_t motion_profile_init(motion_profile_t *mp) {
	return motion_profile_reset(mp);
}

esp_err_t motion_profile_reset(motion_profile_t *mp) {
	mp->base_time_ms = get_esp_uptime_ms();
	return ESP_OK;
}

float motion_profile_get_pos(motion_profile_t *mp) {
	uint64_t elapse_time_ms = get_esp_uptime_ms() - mp->base_time_ms;
	uint32_t duration_ms = mp->duration_ms;

	if (elapse_time_ms > duration_ms) elapse_time_ms = duration_ms;
	float x = (float)elapse_time_ms / (float)duration_ms;
	//uint16_t index = (uint16_t)(BEZIER_TABLE_SIZE * ((float)elapse_time_ms / (float)duration_ms));

	switch(mp->transition) {
		case (EASE_LINEAR_TRANSITION):
			return bezier_lookup(ease_linear_transition, x);
			break;
		case (EASE_IN_TRANSITION):
			return bezier_lookup(ease_in_transition, x);
			break;
		case (EASE_OUT_TRANSITION):
			return bezier_lookup(ease_out_transition, x);
			break;
		case (EASE_IN_OUT_TRANSITIOn):
			return bezier_lookup(ease_in_out_transition, x);
			break;
		default: 
			return bezier_lookup(ease_linear_transition, x);
	}
}


