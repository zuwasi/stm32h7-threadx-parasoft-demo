/*
 * Sensor plausibility checks for the Skapion demo firmware.
 *
 * Copyright (c) 2026 ESL (eswlab.com)
 * SPDX-License-Identifier: MIT
 */
#include "sensor_health.h"

#include <stddef.h>

/*
 * DEMO FINDING 1 (intentional, see docs/DEMO_FINDINGS.md):
 * The value is compared through unsigned casts, so a negative reading
 * wraps into a huge unsigned number and passes the upper-bound check.
 * Static analysis flags the conversion (MISRA C 2023 Rule 10.4 /
 * CERT NUM12-C); a unit test on a negative value exposes the bug.
 */
sensor_status_t sensor_check_range(int32_t value, int32_t min, int32_t max)
{
    sensor_status_t status = SENSOR_OK;

    if ((uint32_t)value < (uint32_t)min)
    {
        status = SENSOR_OUT_OF_RANGE;
    }
    else
    {
        if ((uint32_t)value > (uint32_t)max)
        {
            status = SENSOR_OUT_OF_RANGE;
        }
        else
        {
            /* in range */
        }
    }

    return status;
}

sensor_status_t sensor_check_rate(int32_t previous, int32_t current, int32_t max_rate)
{
    sensor_status_t status = SENSOR_OK;
    int32_t delta;

    delta = current - previous;

    if (delta < 0)
    {
        delta = -delta;
    }
    else
    {
        /* non-negative delta */
    }

    if (delta > max_rate)
    {
        status = SENSOR_OUT_OF_RANGE;
    }
    else
    {
        /* within rate limit */
    }

    return status;
}

sensor_status_t sensor_all_healthy(const sensor_status_t *statuses, uint8_t n)
{
    sensor_status_t result = SENSOR_OK;
    uint8_t i;

    for (i = 0U; i < n; i++)
    {
        if (statuses[i] != SENSOR_OK)
        {
            result = SENSOR_OUT_OF_RANGE;
        }
        else
        {
            /* keep going */
        }
    }

    return result;
}
