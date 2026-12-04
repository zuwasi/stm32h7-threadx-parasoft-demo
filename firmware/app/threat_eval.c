/*
 * Threat evaluation for the Skapion demo firmware.
 *
 * Copyright (c) 2026 ESL (eswlab.com)
 * SPDX-License-Identifier: MIT
 */
#include "threat_eval.h"

#define THREAT_MAX_RANGE_M      (2000.0f)
#define THREAT_INTERCEPT_RANGE_M (500.0f)
#define THREAT_INTERCEPT_SPEED_MPS (50.0f)
#define THREAT_ALERT_SPEED_MPS  (20.0f)

threat_level_t threat_evaluate(float distance_m, float closing_speed_mps,
                               uint8_t sensors_healthy)
{
    threat_level_t level = THREAT_NONE;

    if (sensors_healthy == 0U)
    {
        level = THREAT_NONE;
    }
    else
    {
        if (distance_m > THREAT_MAX_RANGE_M)
        {
            level = THREAT_NONE;
        }
        else
        {
            if ((closing_speed_mps > THREAT_INTERCEPT_SPEED_MPS) &&
                (distance_m < THREAT_INTERCEPT_RANGE_M))
            {
                level = THREAT_INTERCEPT;
            }
            else
            {
                if (closing_speed_mps > THREAT_ALERT_SPEED_MPS)
                {
                    level = THREAT_ALERT;
                }
                else
                {
                    level = THREAT_WATCH;
                }
            }
        }
    }

    return level;
}

/*
 * DEMO FINDING 3 (intentional, see docs/DEMO_FINDINGS.md):
 * The division is unguarded. A zero or negative closing speed produces
 * infinity or a negative time-to-closest. Static analysis flags the
 * unchecked divisor (CERT FLP32-C / MISRA C 2023); a unit test with a
 * zero closing speed exposes the defect.
 */
float threat_time_to_closest(float distance_m, float closing_speed_mps)
{
    return distance_m / closing_speed_mps;
}
