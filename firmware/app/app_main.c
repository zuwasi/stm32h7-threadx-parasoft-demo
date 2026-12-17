/*
 * Application entry for the Skapion demo firmware (STM32H7 + ThreadX).
 *
 * Runs a deterministic air-defence demo scenario on top of ThreadX:
 *   - a sensor thread produces simulated radar detections of an
 *     approaching target,
 *   - a fusion thread tracks the target, checks sensor plausibility,
 *     evaluates the threat level and drives the mission state machine,
 *   - a monitor thread publishes a heartbeat.
 *
 * The application modules (firmware/app) are plain portable C, which is
 * what Parasoft analyzes and unit-tests on the host.
 *
 * Copyright (c) 2026 ESL (eswlab.com)
 * SPDX-License-Identifier: MIT
 */
#include "tx_api.h"

#include "bsp.h"
#include "mission_state.h"
#include "sensor_health.h"
#include "target_tracker.h"
#include "threat_eval.h"

#define DEMO_STACK_SIZE         (2048)
#define DEMO_BYTE_POOL_SIZE     (16 * 1024)
#define DEMO_QUEUE_DEPTH        (8)

typedef struct
{
    float x;
    float y;
    uint32_t ms;
} detection_msg_t;

TX_BYTE_POOL demo_byte_pool;
TX_MUTEX demo_data_mutex;
TX_QUEUE demo_detection_queue;
TX_THREAD sensor_thread;
TX_THREAD fusion_thread;
TX_THREAD monitor_thread;

static detection_msg_t demo_queue_storage[DEMO_QUEUE_DEPTH];
static detection_msg_t demo_pending_detection;
static uint8_t demo_pending_valid;

static void sensor_thread_entry(ULONG arg);
static void fusion_thread_entry(ULONG arg);
static void monitor_thread_entry(ULONG arg);
static void demo_publish_detection(void);

void tx_application_define(void *first_unused_memory)
{
    CHAR *pointer;

    bsp_log("DEMO: tx_application_define\r\n");
    tx_byte_pool_create(&demo_byte_pool, "demo byte pool",
                        (VOID *)first_unused_memory, DEMO_BYTE_POOL_SIZE);

    tx_mutex_create(&demo_data_mutex, "demo data mutex", TX_NO_INHERIT);

    tx_queue_create(&demo_detection_queue, "detection queue",
                    sizeof(detection_msg_t) / sizeof(ULONG),
                    demo_queue_storage, sizeof(demo_queue_storage));

    tx_byte_allocate(&demo_byte_pool, (VOID **)&pointer, DEMO_STACK_SIZE, TX_NO_WAIT);
    tx_thread_create(&sensor_thread, "sensor thread", sensor_thread_entry, 0,
                     pointer, DEMO_STACK_SIZE, 5, 5, TX_NO_TIME_SLICE, TX_AUTO_START);

    tx_byte_allocate(&demo_byte_pool, (VOID **)&pointer, DEMO_STACK_SIZE, TX_NO_WAIT);
    tx_thread_create(&fusion_thread, "fusion thread", fusion_thread_entry, 0,
                     pointer, DEMO_STACK_SIZE, 4, 4, TX_NO_TIME_SLICE, TX_AUTO_START);

    tx_byte_allocate(&demo_byte_pool, (VOID **)&pointer, DEMO_STACK_SIZE, TX_NO_WAIT);
    tx_thread_create(&monitor_thread, "monitor thread", monitor_thread_entry, 0,
                     pointer, DEMO_STACK_SIZE, 6, 6, TX_NO_TIME_SLICE, TX_AUTO_START);
}

static void sensor_thread_entry(ULONG arg)
{
    /* Deterministic scenario: a target at x = 0 m approaching along north
       from y = 1500 m at 60 m/s. One simulated second per iteration. */
    float y = 1500.0f;
    uint32_t t_ms = 0U;
    UINT iteration;

    (void)arg;

    for (iteration = 0U; iteration < 40U; iteration++)
    {
        demo_pending_detection.x = 0.0f;
        demo_pending_detection.y = y;
        demo_pending_detection.ms = t_ms;
        demo_pending_valid = 1U;
        demo_publish_detection();

        y -= 60.0f;
        t_ms += 1000U;
        tx_thread_sleep(10); /* 100 ms of simulated sensor period */
    }

    demo_pending_valid = 0U;
    tx_thread_terminate(&sensor_thread);
}

static void fusion_thread_entry(ULONG arg)
{
    track_t track;
    mission_state_t mission = MISSION_IDLE;
    UINT iteration;
    uint8_t started = 0U;

    (void)arg;

    track_init(&track);
    bsp_log("DEMO: mission start, state=%d\r\n", (int)mission);

    for (iteration = 0U; iteration < 60U; iteration++)
    {
        detection_msg_t msg;

        if (tx_queue_receive(&demo_detection_queue, &msg, 100) == TX_SUCCESS)
        {
            sensor_status_t health;
            float distance;
            float closing;
            threat_level_t level;
            mission_event_t event;

            /* Plausibility check before anything touches the track.
               The simulated sensor occasionally drops a wild reading. */
            if (iteration == 15U)
            {
                msg.y += 10000.0f; /* implausible jump */
            }

            health = sensor_check_range((int32_t)(msg.y * 10.0f), 0, 20000);

            if (health != SENSOR_OK)
            {
                bsp_log("DEMO: sensor reading rejected (iteration %d)\r\n", (int)iteration);
                continue;
            }

            track_update(&track, msg.x, msg.y, msg.ms);

            distance = msg.y;
            closing = 60.0f;

            level = threat_evaluate(distance, closing, 1U);

            if (started == 0U)
            {
                started = 1U;
                event = MISSION_EVENT_START;
            }
            else
            {
                if (msg.y < 100.0f)
                {
                    /* target neutralized at close range */
                    event = MISSION_EVENT_THREAT_GONE;
                }
                else
                {
                    switch (level)
                    {
                        case THREAT_INTERCEPT:
                            event = MISSION_EVENT_THREAT_INTERCEPT;
                            break;
                        case THREAT_ALERT:
                            event = MISSION_EVENT_THREAT_ALERT;
                            break;
                        default:
                            event = MISSION_EVENT_THREAT_ALERT;
                            break;
                    }
                }
            }

            mission = mission_step(mission, event);

            bsp_log("DEMO t=%dms y=%dm level=%d mission=%d\r\n",
                    (int)msg.ms, (int)msg.y, (int)level, (int)mission);

            if (mission == MISSION_SAFE)
            {
                break;
            }
        }
        else
        {
            /* no detection yet */
        }
    }

    bsp_log("DEMO: mission end, state=%d\r\n", (int)mission);
    bsp_exit(0); /* on QEMU this ends the emulator run; on hardware it returns */
    tx_thread_terminate(&fusion_thread);
}

static void monitor_thread_entry(ULONG arg)
{
    (void)arg;

    for (;;)
    {
        tx_thread_sleep(100); /* one simulated second */
        bsp_log("DEMO: heartbeat t=%dms\r\n", (int)bsp_now_ms());
    }
}

/* Push pending detections from the sensor thread to the fusion thread. */
void demo_publish_detection(void)
{
    if (demo_pending_valid != 0U)
    {
        if (tx_mutex_get(&demo_data_mutex, TX_WAIT_FOREVER) == TX_SUCCESS)
        {
            tx_queue_send(&demo_detection_queue, &demo_pending_detection, TX_NO_WAIT);
            tx_mutex_put(&demo_data_mutex);
        }
    }
}

int main(void)
{
    bsp_log("DEMO: main, starting kernel\r\n");
    tx_kernel_enter();
    return 0;
}
