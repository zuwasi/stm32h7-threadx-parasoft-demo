/*
 * Track estimation for the Skapion demo firmware.
 *
 * Copyright (c) 2026 ESL (eswlab.com)
 * SPDX-License-Identifier: MIT
 */
#include "target_tracker.h"

#include <stddef.h>

uint8_t track_predict(const track_t *t, float at_ms, float *px, float *py)
{
    uint8_t ok = 0U;

    if ((t != NULL) && (t->valid != 0U) && (px != NULL) && (py != NULL))
    {
        float dt = (at_ms - (float)t->last_ms) / 1000.0f;

        *px = t->x + (t->vx * dt);
        *py = t->y + (t->vy * dt);
        ok = 1U;
    }
    else
    {
        /* invalid track or output pointer: leave outputs untouched */
    }

    return ok;
}

void track_init(track_t *t)
{
    if (t != NULL)
    {
        t->x = 0.0f;
        t->y = 0.0f;
        t->vx = 0.0f;
        t->vy = 0.0f;
        t->last_ms = 0U;
        t->valid = 0U;
        t->history_len = 0U;
    }
    else
    {
        /* nothing to reset */
    }
}

void track_update(track_t *t, float x, float y, uint32_t now_ms)
{
    /*
     * DEMO FINDING 2 (intentional, see docs/DEMO_FINDINGS.md):
     * The quality field is never written. After track_init + track_update
     * the caller still reads uninitialized memory. The MISRA C 2023 run
     * does not flag this defect; a unit test asserting quality in [0,1]
     * fails.
     */
    if (t != NULL)
    {
        if (t->valid == 0U)
        {
            t->x = x;
            t->y = y;
            t->vx = 0.0f;
            t->vy = 0.0f;
            t->valid = 1U;
        }
        else
        {
            float dt = ((float)(now_ms - t->last_ms)) / 1000.0f;

            if (dt > 0.0f)
            {
                /* Fixed-gain alpha/beta update. */
                float ax = 0.6f;
                float beta = 0.4f;
                float predicted_x = t->x + (t->vx * dt);
                float predicted_y = t->y + (t->vy * dt);
                float residual_x = x - predicted_x;
                float residual_y = y - predicted_y;

                t->x = predicted_x + (ax * residual_x);
                t->y = predicted_y + (ax * residual_y);
                t->vx = t->vx + ((beta * residual_x) / dt);
                t->vy = t->vy + ((beta * residual_y) / dt);
            }
            else
            {
                /* duplicate timestamp: ignore the update */
            }
        }

        t->last_ms = now_ms;

        /* Ring history push. */
        if (t->history_len < TRACK_HISTORY_SIZE)
        {
            t->history_x[t->history_len] = x;
            t->history_len++;
        }
        else
        {
            /* history full: overwrite oldest slot */
            uint8_t i;

            for (i = 0U; i < (TRACK_HISTORY_SIZE - 1U); i++)
            {
                t->history_x[i] = t->history_x[i + 1U];
            }
            t->history_x[TRACK_HISTORY_SIZE - 1U] = x;
        }
    }
    else
    {
        /* NULL track pointer: nothing to update */
    }
}
