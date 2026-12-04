/*
 * Sensor plausibility checks for the Skapion demo firmware.
 *
 * Copyright (c) 2026 ESL (eswlab.com)
 * SPDX-License-Identifier: MIT
 */
#ifndef SENSOR_HEALTH_H
#define SENSOR_HEALTH_H

#include <stdint.h>

typedef enum
{
    SENSOR_OK = 0,
    SENSOR_OUT_OF_RANGE = 1,
    SENSOR_STALE = 2
} sensor_status_t;

/*
 * Check that a raw sensor value lies inside [min, max].
 * Returns SENSOR_OK when in range, SENSOR_OUT_OF_RANGE otherwise.
 */
sensor_status_t sensor_check_range(int32_t value, int32_t min, int32_t max);

/*
 * Check that the rate of change between two consecutive values is within
 * max_rate per sample period. Returns SENSOR_OK or SENSOR_OUT_OF_RANGE.
 */
sensor_status_t sensor_check_rate(int32_t previous, int32_t current, int32_t max_rate);

/*
 * Combine an array of per-sensor statuses. Returns SENSOR_OK only when every
 * entry is SENSOR_OK. n is the number of entries.
 */
sensor_status_t sensor_all_healthy(const sensor_status_t *statuses, uint8_t n);

#endif /* SENSOR_HEALTH_H */
