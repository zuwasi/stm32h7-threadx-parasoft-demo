/*
 * Threat evaluation for the Skapion demo firmware.
 *
 * Copyright (c) 2026 ESL (eswlab.com)
 * SPDX-License-Identifier: MIT
 */
#ifndef THREAT_EVAL_H
#define THREAT_EVAL_H

#include <stdint.h>

typedef enum
{
    THREAT_NONE = 0,
    THREAT_WATCH = 1,
    THREAT_ALERT = 2,
    THREAT_INTERCEPT = 3
} threat_level_t;

/*
 * Evaluate the threat level of one track:
 *   - unhealthy sensors always yield THREAT_NONE
 *   - far tracks (> max_range_m) yield THREAT_NONE
 *   - fast closing tracks within intercept_range_m yield THREAT_INTERCEPT
 *   - moderately closing tracks yield THREAT_ALERT
 *   - everything else yields THREAT_WATCH
 */
threat_level_t threat_evaluate(float distance_m, float closing_speed_mps,
                               uint8_t sensors_healthy);

/*
 * Estimated time until closest approach, in seconds.
 * closing_speed_mps is the closing speed (positive = approaching).
 */
float threat_time_to_closest(float distance_m, float closing_speed_mps);

#endif /* THREAT_EVAL_H */
