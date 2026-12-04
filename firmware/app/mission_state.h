/*
 * Mission state machine for the Skapion demo firmware.
 *
 * Copyright (c) 2026 ESL (eswlab.com)
 * SPDX-License-Identifier: MIT
 */
#ifndef MISSION_STATE_H
#define MISSION_STATE_H

#include <stdint.h>
#include "threat_eval.h"

typedef enum
{
    MISSION_IDLE = 0,
    MISSION_TRACKING = 1,
    MISSION_ENGAGED = 2,
    MISSION_SAFE = 3
} mission_state_t;

typedef enum
{
    MISSION_EVENT_START = 0,
    MISSION_EVENT_THREAT_ALERT = 1,
    MISSION_EVENT_THREAT_INTERCEPT = 2,
    MISSION_EVENT_THREAT_GONE = 3,
    MISSION_EVENT_ABORT = 4,
    MISSION_EVENT_RESET = 5
} mission_event_t;

/*
 * Advance the mission state machine by one event. Returns the new state.
 * Unknown events leave the state unchanged.
 */
mission_state_t mission_step(mission_state_t state, mission_event_t event);

#endif /* MISSION_STATE_H */
