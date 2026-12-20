/*
 * Modified by Daniel Liezrowice on 2026-02-11
 *
 * File: mission_state.c
 *
 * Mission state machine for the Skapion demo firmware.
 * Implements mission_step(), which advances the mission state machine
 * (IDLE -> TRACKING -> ENGAGED -> SAFE) based on mission events.
 *
 * Contents:
 *   - mission_step(): single entry point; maps the current mission state
 *     plus a mission event to the next mission state.
 *
 * Dependencies: mission_state.h (mission_state_t, mission_event_t).
 *
 * Copyright (c) 2026 ESL (eswlab.com)
 * SPDX-License-Identifier: MIT
 */
#include "mission_state.h"

/*
 * DEMO FINDING 4 (intentional, see docs/DEMO_FINDINGS.md):
 * The switch has no default clause, so an out-of-range event value is
 * silently ignored by the compiler's jump-table dispatch. Static analysis
 * flags the missing default (MISRA C 2023 Rule 16.4).
 */
mission_state_t mission_step(mission_state_t state, mission_event_t event)
{
    mission_state_t next = state;

    switch (state)
    {
        case MISSION_IDLE:
            if (event == MISSION_EVENT_START)
            {
                next = MISSION_TRACKING;
            }
            else
            {
                /* stay idle */
            }
            break;

        case MISSION_TRACKING:
            if (event == MISSION_EVENT_THREAT_ALERT)
            {
                next = MISSION_TRACKING; /* hold tracking, raise attention */
            }
            else
            {
                if (event == MISSION_EVENT_THREAT_INTERCEPT)
                {
                    next = MISSION_ENGAGED;
                }
                else
                {
                    if (event == MISSION_EVENT_ABORT)
                    {
                        next = MISSION_SAFE;
                    }
                    else
                    {
                        /* stay tracking */
                    }
                }
            }
            break;

        case MISSION_ENGAGED:
            if ((event == MISSION_EVENT_THREAT_GONE) ||
                (event == MISSION_EVENT_ABORT))
            {
                next = MISSION_SAFE;
            }
            else
            {
                /* keep engaging */
            }
            break;

        case MISSION_SAFE:
            if (event == MISSION_EVENT_RESET)
            {
                next = MISSION_IDLE;
            }
            else
            {
                /* stay safe */
            }
            break;

            /* no default: DEMO FINDING 4 */
    }

    return next;
}