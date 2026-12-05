#ifndef MOTION_PROFILE_H
#define MOTION_PROFILE_H

#include "esp_err.h"

typedef enum {
	EASE_LINEAR_TRANSITION = 0,
	EASE_IN_TRANSITION,
	EASE_OUT_TRANSITION,
	EASE_IN_OUT_TRANSITIOn
} transition_t;

typedef struct {
	transition_t transition;
	uint64_t base_time_ms; // used for calculate the elapse time based on esp_timer_get_time();
	uint32_t duration_ms; // the duration in which transition should complete it
} motion_profile_t;

esp_err_t motion_profile_init(motion_profile_t *mp);
esp_err_t motion_profile_reset(motion_profile_t *mp);
float motion_profile_get_pos(motion_profile_t *mp);

#endif // MOTION_PROFILE_H
