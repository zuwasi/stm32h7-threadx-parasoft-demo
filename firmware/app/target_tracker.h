/*
 * Track estimation for the Skapion demo firmware.
 *
 * Maintains a simple kinematic track (position + velocity) from noisy
 * detections, using a fixed-gain alpha/beta filter.
 *
 * Copyright (c) 2026 ESL (eswlab.com)
 * SPDX-License-Identifier: MIT
 */
#ifndef TARGET_TRACKER_H
#define TARGET_TRACKER_H

#include <stdint.h>

#define TRACK_HISTORY_SIZE (8U)

typedef struct
{
    float x;             /* east position, m              */
    float y;             /* north position, m             */
    float vx;            /* east velocity, m/s            */
    float vy;            /* north velocity, m/s           */
    float quality;       /* 0.0 .. 1.0 track quality      */
    uint32_t last_ms;    /* timestamp of last update      */
    uint8_t valid;       /* track has at least one update */
    float history_x[TRACK_HISTORY_SIZE];
    uint8_t history_len;
} track_t;

/* Reset the track to the "no detection yet" state. */
void track_init(track_t *t);

/*
 * Fuse one detection into the track. now_ms is the detection timestamp
 * in milliseconds. The first call initialises position and leaves the
 * velocity at zero.
 */
void track_update(track_t *t, float x, float y, uint32_t now_ms);

/*
 * Predict the track position at at_ms and store it in px/py.
 * Returns 0 and leaves px/py untouched when the track is not valid.
 */
uint8_t track_predict(const track_t *t, float at_ms, float *px, float *py);

#endif /* TARGET_TRACKER_H */
