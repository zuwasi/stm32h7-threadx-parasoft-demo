/*
 * Hand-authored unit tests for the Skapion demo firmware application core.
 *
 * The first three tests are the "red" tests: they expose the intentional
 * demo defects documented in docs/DEMO_FINDINGS.md. The remaining tests
 * pass and serve as the regression baseline for the modules.
 *
 * Copyright (c) 2026 ESL (eswlab.com)
 * SPDX-License-Identifier: MIT
 */
#include "cpptest.h"

#include "mission_state.h"
#include "sensor_health.h"
#include "target_tracker.h"
#include "threat_eval.h"

CPPTEST_TEST_SUITE(TestSuite_demo_findings);
        CPPTEST_TEST(TestSuite_demo_findings_test_negative_value_rejected);
        CPPTEST_TEST(TestSuite_demo_findings_test_quality_within_bounds);
        CPPTEST_TEST(TestSuite_demo_findings_test_time_to_closest_finite_for_zero_speed);
        CPPTEST_TEST(TestSuite_demo_findings_test_range_accepts_valid_value);
        CPPTEST_TEST(TestSuite_demo_findings_test_range_rejects_above_max);
        CPPTEST_TEST(TestSuite_demo_findings_test_rate_detects_jump);
        CPPTEST_TEST(TestSuite_demo_findings_test_all_healthy_mixed);
        CPPTEST_TEST(TestSuite_demo_findings_test_predict_valid_track);
        CPPTEST_TEST(TestSuite_demo_findings_test_threat_levels);
        CPPTEST_TEST(TestSuite_demo_findings_test_mission_happy_path);
        CPPTEST_TEST(TestSuite_demo_findings_test_mission_unknown_event_stays);
CPPTEST_TEST_SUITE_END();

void TestSuite_demo_findings_testSuiteSetUp(void);
void TestSuite_demo_findings_testSuiteTearDown(void);
void TestSuite_demo_findings_setUp(void);
void TestSuite_demo_findings_tearDown(void);

CPPTEST_TEST_SUITE_REGISTRATION(TestSuite_demo_findings);

void TestSuite_demo_findings_testSuiteSetUp(void) {}
void TestSuite_demo_findings_testSuiteTearDown(void) {}
void TestSuite_demo_findings_setUp(void) {}
void TestSuite_demo_findings_tearDown(void) {}

/*
 * DEMO FINDING 1: sensor_check_range compares through unsigned casts,
 * so a valid negative reading inside a mixed-sign range wraps and is
 * rejected (expected OK, reported OUT_OF_RANGE).
 */
/* CPPTEST_TEST_CASE_BEGIN TestSuite_demo_findings_test_negative_value_rejected */
// @req REQ-001
void TestSuite_demo_findings_test_negative_value_rejected(void)
{
    sensor_status_t status = sensor_check_range(-5, -100, 50);

    CPPTEST_ASSERT_ENUM_EQUAL(sensor_status_t, SENSOR_OK, status);
}
/* CPPTEST_TEST_CASE_END TestSuite_demo_findings_test_negative_value_rejected */

/*
 * DEMO FINDING 2: the track quality field is never written, so it holds
 * uninitialized memory after the first update.
 */
/* CPPTEST_TEST_CASE_BEGIN TestSuite_demo_findings_test_quality_within_bounds */
// @req REQ-002
void TestSuite_demo_findings_test_quality_within_bounds(void)
{
    track_t track;
    float q;

    track_init(&track);
    track_update(&track, 10.0f, 20.0f, 1000U);

    q = track.quality;
    CPPTEST_ASSERT((q >= 0.0f) && (q <= 1.0f));
}
/* CPPTEST_TEST_CASE_END TestSuite_demo_findings_test_quality_within_bounds */

/*
 * DEMO FINDING 3: threat_time_to_closest divides by the closing speed
 * without guarding against zero, producing infinity.
 */
/* CPPTEST_TEST_CASE_BEGIN TestSuite_demo_findings_test_time_to_closest_finite_for_zero_speed */
// @req REQ-003
void TestSuite_demo_findings_test_time_to_closest_finite_for_zero_speed(void)
{
    float t = threat_time_to_closest(500.0f, 0.0f);

    CPPTEST_ASSERT((t > 0.0f) && (t < 1000000.0f));
}
/* CPPTEST_TEST_CASE_END TestSuite_demo_findings_test_time_to_closest_finite_for_zero_speed */

/* CPPTEST_TEST_CASE_BEGIN TestSuite_demo_findings_test_range_accepts_valid_value */
// @req REQ-001
void TestSuite_demo_findings_test_range_accepts_valid_value(void)
{
    sensor_status_t status = sensor_check_range(50, 0, 100);

    CPPTEST_ASSERT_ENUM_EQUAL(sensor_status_t, SENSOR_OK, status);
}
/* CPPTEST_TEST_CASE_END TestSuite_demo_findings_test_range_accepts_valid_value */

/* CPPTEST_TEST_CASE_BEGIN TestSuite_demo_findings_test_range_rejects_above_max */
// @req REQ-001
void TestSuite_demo_findings_test_range_rejects_above_max(void)
{
    sensor_status_t status = sensor_check_range(150, 0, 100);

    CPPTEST_ASSERT_ENUM_EQUAL(sensor_status_t, SENSOR_OUT_OF_RANGE, status);
}
/* CPPTEST_TEST_CASE_END TestSuite_demo_findings_test_range_rejects_above_max */

/* CPPTEST_TEST_CASE_BEGIN TestSuite_demo_findings_test_rate_detects_jump */
// @req REQ-008
void TestSuite_demo_findings_test_rate_detects_jump(void)
{
    sensor_status_t status = sensor_check_rate(0, 200, 50);

    CPPTEST_ASSERT_ENUM_EQUAL(sensor_status_t, SENSOR_OUT_OF_RANGE, status);
}
/* CPPTEST_TEST_CASE_END TestSuite_demo_findings_test_rate_detects_jump */

/* CPPTEST_TEST_CASE_BEGIN TestSuite_demo_findings_test_all_healthy_mixed */
// @req REQ-009
void TestSuite_demo_findings_test_all_healthy_mixed(void)
{
    sensor_status_t statuses[2];
    sensor_status_t result;

    statuses[0] = SENSOR_OK;
    statuses[1] = SENSOR_OUT_OF_RANGE;

    result = sensor_all_healthy(statuses, 2U);

    CPPTEST_ASSERT_ENUM_EQUAL(sensor_status_t, SENSOR_OUT_OF_RANGE, result);
}
/* CPPTEST_TEST_CASE_END TestSuite_demo_findings_test_all_healthy_mixed */

/* CPPTEST_TEST_CASE_BEGIN TestSuite_demo_findings_test_predict_valid_track */
// @req REQ-004
void TestSuite_demo_findings_test_predict_valid_track(void)
{
    track_t track;
    float px;
    float py;
    uint8_t ok;

    track_init(&track);
    track_update(&track, 10.0f, 20.0f, 1000U);

    ok = track_predict(&track, 2000.0f, &px, &py);

    CPPTEST_ASSERT_INTEGER_EQUAL(1, (int)ok);
    CPPTEST_ASSERT_DOUBLES_EQUAL(10.0, (double)px, 0.001);
    CPPTEST_ASSERT_DOUBLES_EQUAL(20.0, (double)py, 0.001);
}
/* CPPTEST_TEST_CASE_END TestSuite_demo_findings_test_predict_valid_track */

/* CPPTEST_TEST_CASE_BEGIN TestSuite_demo_findings_test_threat_levels */
// @req REQ-005
void TestSuite_demo_findings_test_threat_levels(void)
{
    CPPTEST_ASSERT_ENUM_EQUAL(threat_level_t, THREAT_ALERT,
                              threat_evaluate(1500.0f, 60.0f, 1U));
    CPPTEST_ASSERT_ENUM_EQUAL(threat_level_t, THREAT_INTERCEPT,
                              threat_evaluate(300.0f, 60.0f, 1U));
    CPPTEST_ASSERT_ENUM_EQUAL(threat_level_t, THREAT_NONE,
                              threat_evaluate(3000.0f, 60.0f, 1U));
    CPPTEST_ASSERT_ENUM_EQUAL(threat_level_t, THREAT_WATCH,
                              threat_evaluate(300.0f, 10.0f, 1U));
    CPPTEST_ASSERT_ENUM_EQUAL(threat_level_t, THREAT_NONE,
                              threat_evaluate(300.0f, 60.0f, 0U));
}
/* CPPTEST_TEST_CASE_END TestSuite_demo_findings_test_threat_levels */

/* CPPTEST_TEST_CASE_BEGIN TestSuite_demo_findings_test_mission_happy_path */
// @req REQ-006
void TestSuite_demo_findings_test_mission_happy_path(void)
{
    mission_state_t state = MISSION_IDLE;

    state = mission_step(state, MISSION_EVENT_START);
    CPPTEST_ASSERT_ENUM_EQUAL(mission_state_t, MISSION_TRACKING, state);

    state = mission_step(state, MISSION_EVENT_THREAT_INTERCEPT);
    CPPTEST_ASSERT_ENUM_EQUAL(mission_state_t, MISSION_ENGAGED, state);

    state = mission_step(state, MISSION_EVENT_THREAT_GONE);
    CPPTEST_ASSERT_ENUM_EQUAL(mission_state_t, MISSION_SAFE, state);

    state = mission_step(state, MISSION_EVENT_RESET);
    CPPTEST_ASSERT_ENUM_EQUAL(mission_state_t, MISSION_IDLE, state);
}
/* CPPTEST_TEST_CASE_END TestSuite_demo_findings_test_mission_happy_path */

/*
 * Documents MISRA C 2023 Rule 16.4 (missing default clause): an unknown
 * event value must not change the mission state.
 */
/* CPPTEST_TEST_CASE_BEGIN TestSuite_demo_findings_test_mission_unknown_event_stays */
// @req REQ-007
void TestSuite_demo_findings_test_mission_unknown_event_stays(void)
{
    mission_state_t state = mission_step(MISSION_IDLE, (mission_event_t)99);

    CPPTEST_ASSERT_ENUM_EQUAL(mission_state_t, MISSION_IDLE, state);
}
/* CPPTEST_TEST_CASE_END TestSuite_demo_findings_test_mission_unknown_event_stays */
