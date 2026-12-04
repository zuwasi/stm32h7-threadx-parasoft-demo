#include "cpptest.h"

/* CPPTEST_TEST_SUITE_CODE_BEGIN AdditionalIncludes */
/* CPPTEST_TEST_SUITE_CODE_END AdditionalIncludes */

CPPTEST_CONTEXT("SkapionDemo/AppCore/mission_state.c");
CPPTEST_TEST_SUITE_INCLUDED_TO("SkapionDemo/AppCore/mission_state.c");

EXTERN_C_LINKAGE void TestSuite_mission_state_c_46377104_testSuiteBegin(void);
EXTERN_C_LINKAGE int TestSuite_mission_state_c_46377104_callTest(const char*);

CPPTEST_TEST_SUITE(TestSuite_mission_state_c_46377104);
        CPPTEST_TEST_SUITE_SETUP(TestSuite_mission_state_c_46377104_testSuiteSetUp);
        CPPTEST_TEST(TestSuite_mission_state_c_46377104_test_mission_step_1);
        CPPTEST_TEST(TestSuite_mission_state_c_46377104_test_mission_step_10);
        CPPTEST_TEST(TestSuite_mission_state_c_46377104_test_mission_step_2);
        CPPTEST_TEST(TestSuite_mission_state_c_46377104_test_mission_step_3);
        CPPTEST_TEST(TestSuite_mission_state_c_46377104_test_mission_step_4);
        CPPTEST_TEST(TestSuite_mission_state_c_46377104_test_mission_step_5);
        CPPTEST_TEST(TestSuite_mission_state_c_46377104_test_mission_step_6);
        CPPTEST_TEST(TestSuite_mission_state_c_46377104_test_mission_step_7);
        CPPTEST_TEST(TestSuite_mission_state_c_46377104_test_mission_step_8);
        CPPTEST_TEST(TestSuite_mission_state_c_46377104_test_mission_step_9);
        CPPTEST_TEST_SUITE_TEARDOWN(TestSuite_mission_state_c_46377104_testSuiteTearDown);
CPPTEST_TEST_SUITE_END();
        
void TestSuite_mission_state_c_46377104_test_mission_step_1(void);
void TestSuite_mission_state_c_46377104_test_mission_step_10(void);
void TestSuite_mission_state_c_46377104_test_mission_step_2(void);
void TestSuite_mission_state_c_46377104_test_mission_step_3(void);
void TestSuite_mission_state_c_46377104_test_mission_step_4(void);
void TestSuite_mission_state_c_46377104_test_mission_step_5(void);
void TestSuite_mission_state_c_46377104_test_mission_step_6(void);
void TestSuite_mission_state_c_46377104_test_mission_step_7(void);
void TestSuite_mission_state_c_46377104_test_mission_step_8(void);
void TestSuite_mission_state_c_46377104_test_mission_step_9(void);

CPPTEST_TEST_SUITE_REGISTRATION(TestSuite_mission_state_c_46377104);

void TestSuite_mission_state_c_46377104_testSuiteSetUp(void);
void TestSuite_mission_state_c_46377104_testSuiteSetUp(void)
{
/* CPPTEST_TEST_SUITE_CODE_BEGIN TestSuiteSetUp */
/* CPPTEST_TEST_SUITE_CODE_END TestSuiteSetUp */
}

void TestSuite_mission_state_c_46377104_testSuiteTearDown(void);
void TestSuite_mission_state_c_46377104_testSuiteTearDown(void)
{
/* CPPTEST_TEST_SUITE_CODE_BEGIN TestSuiteTearDown */
/* CPPTEST_TEST_SUITE_CODE_END TestSuiteTearDown */
}

void TestSuite_mission_state_c_46377104_setUp(void);
void TestSuite_mission_state_c_46377104_setUp(void)
{
/* CPPTEST_TEST_SUITE_CODE_BEGIN TestCaseSetUp */
/* CPPTEST_TEST_SUITE_CODE_END TestCaseSetUp */
}

void TestSuite_mission_state_c_46377104_tearDown(void);
void TestSuite_mission_state_c_46377104_tearDown(void)
{
/* CPPTEST_TEST_SUITE_CODE_BEGIN TestCaseTearDown */
/* CPPTEST_TEST_SUITE_CODE_END TestCaseTearDown */
}


/* CPPTEST_TEST_CASE_BEGIN test_mission_step_1 */
/* CPPTEST_TEST_CASE_CONTEXT mission_state_t mission_step(mission_state_t, mission_event_t) */
void TestSuite_mission_state_c_46377104_test_mission_step_1()
{
    /* Pre-condition initialization */
    /* Initializing argument 1 (state) */ 
    mission_state_t _state  = MISSION_IDLE;
    /* Initializing argument 2 (event) */ 
    mission_event_t _event  = MISSION_EVENT_START;
    {
        /* Tested function call */
        mission_state_t _return  = mission_step(_state, _event);
        /* Post-condition check */
        CPPTEST_POST_CONDITION_ENUM(mission_state_t, "mission_state_t _return", ( _return ));
    }
}
/* CPPTEST_TEST_CASE_END test_mission_step_1 */

/* CPPTEST_TEST_CASE_BEGIN test_mission_step_10 */
/* CPPTEST_TEST_CASE_CONTEXT mission_state_t mission_step(mission_state_t, mission_event_t) */
void TestSuite_mission_state_c_46377104_test_mission_step_10()
{
    /* Pre-condition initialization */
    /* Initializing argument 1 (state) */ 
    mission_state_t _state  = MISSION_TRACKING;
    /* Initializing argument 2 (event) */ 
    mission_event_t _event  = MISSION_EVENT_RESET;
    {
        /* Tested function call */
        mission_state_t _return  = mission_step(_state, _event);
        /* Post-condition check */
        CPPTEST_POST_CONDITION_ENUM(mission_state_t, "mission_state_t _return", ( _return ));
    }
}
/* CPPTEST_TEST_CASE_END test_mission_step_10 */

/* CPPTEST_TEST_CASE_BEGIN test_mission_step_2 */
/* CPPTEST_TEST_CASE_CONTEXT mission_state_t mission_step(mission_state_t, mission_event_t) */
void TestSuite_mission_state_c_46377104_test_mission_step_2()
{
    /* Pre-condition initialization */
    /* Initializing argument 1 (state) */ 
    mission_state_t _state  = MISSION_TRACKING;
    /* Initializing argument 2 (event) */ 
    mission_event_t _event  = MISSION_EVENT_START;
    {
        /* Tested function call */
        mission_state_t _return  = mission_step(_state, _event);
        /* Post-condition check */
        CPPTEST_POST_CONDITION_ENUM(mission_state_t, "mission_state_t _return", ( _return ));
    }
}
/* CPPTEST_TEST_CASE_END test_mission_step_2 */

/* CPPTEST_TEST_CASE_BEGIN test_mission_step_3 */
/* CPPTEST_TEST_CASE_CONTEXT mission_state_t mission_step(mission_state_t, mission_event_t) */
void TestSuite_mission_state_c_46377104_test_mission_step_3()
{
    /* Pre-condition initialization */
    /* Initializing argument 1 (state) */ 
    mission_state_t _state  = MISSION_SAFE;
    /* Initializing argument 2 (event) */ 
    mission_event_t _event  = MISSION_EVENT_START;
    {
        /* Tested function call */
        mission_state_t _return  = mission_step(_state, _event);
        /* Post-condition check */
        CPPTEST_POST_CONDITION_ENUM(mission_state_t, "mission_state_t _return", ( _return ));
    }
}
/* CPPTEST_TEST_CASE_END test_mission_step_3 */

/* CPPTEST_TEST_CASE_BEGIN test_mission_step_4 */
/* CPPTEST_TEST_CASE_CONTEXT mission_state_t mission_step(mission_state_t, mission_event_t) */
void TestSuite_mission_state_c_46377104_test_mission_step_4()
{
    /* Pre-condition initialization */
    /* Initializing argument 1 (state) */ 
    mission_state_t _state  = MISSION_TRACKING;
    /* Initializing argument 2 (event) */ 
    mission_event_t _event  = MISSION_EVENT_THREAT_ALERT;
    {
        /* Tested function call */
        mission_state_t _return  = mission_step(_state, _event);
        /* Post-condition check */
        CPPTEST_POST_CONDITION_ENUM(mission_state_t, "mission_state_t _return", ( _return ));
    }
}
/* CPPTEST_TEST_CASE_END test_mission_step_4 */

/* CPPTEST_TEST_CASE_BEGIN test_mission_step_5 */
/* CPPTEST_TEST_CASE_CONTEXT mission_state_t mission_step(mission_state_t, mission_event_t) */
void TestSuite_mission_state_c_46377104_test_mission_step_5()
{
    /* Pre-condition initialization */
    /* Initializing argument 1 (state) */ 
    mission_state_t _state  = MISSION_SAFE;
    /* Initializing argument 2 (event) */ 
    mission_event_t _event  = MISSION_EVENT_THREAT_ALERT;
    {
        /* Tested function call */
        mission_state_t _return  = mission_step(_state, _event);
        /* Post-condition check */
        CPPTEST_POST_CONDITION_ENUM(mission_state_t, "mission_state_t _return", ( _return ));
    }
}
/* CPPTEST_TEST_CASE_END test_mission_step_5 */

/* CPPTEST_TEST_CASE_BEGIN test_mission_step_6 */
/* CPPTEST_TEST_CASE_CONTEXT mission_state_t mission_step(mission_state_t, mission_event_t) */
void TestSuite_mission_state_c_46377104_test_mission_step_6()
{
    /* Pre-condition initialization */
    /* Initializing argument 1 (state) */ 
    mission_state_t _state  = MISSION_TRACKING;
    /* Initializing argument 2 (event) */ 
    mission_event_t _event  = MISSION_EVENT_THREAT_INTERCEPT;
    {
        /* Tested function call */
        mission_state_t _return  = mission_step(_state, _event);
        /* Post-condition check */
        CPPTEST_POST_CONDITION_ENUM(mission_state_t, "mission_state_t _return", ( _return ));
    }
}
/* CPPTEST_TEST_CASE_END test_mission_step_6 */

/* CPPTEST_TEST_CASE_BEGIN test_mission_step_7 */
/* CPPTEST_TEST_CASE_CONTEXT mission_state_t mission_step(mission_state_t, mission_event_t) */
void TestSuite_mission_state_c_46377104_test_mission_step_7()
{
    /* Pre-condition initialization */
    /* Initializing argument 1 (state) */ 
    mission_state_t _state  = MISSION_IDLE;
    /* Initializing argument 2 (event) */ 
    mission_event_t _event  = MISSION_EVENT_THREAT_GONE;
    {
        /* Tested function call */
        mission_state_t _return  = mission_step(_state, _event);
        /* Post-condition check */
        CPPTEST_POST_CONDITION_ENUM(mission_state_t, "mission_state_t _return", ( _return ));
    }
}
/* CPPTEST_TEST_CASE_END test_mission_step_7 */

/* CPPTEST_TEST_CASE_BEGIN test_mission_step_8 */
/* CPPTEST_TEST_CASE_CONTEXT mission_state_t mission_step(mission_state_t, mission_event_t) */
void TestSuite_mission_state_c_46377104_test_mission_step_8()
{
    /* Pre-condition initialization */
    /* Initializing argument 1 (state) */ 
    mission_state_t _state  = MISSION_SAFE;
    /* Initializing argument 2 (event) */ 
    mission_event_t _event  = MISSION_EVENT_THREAT_GONE;
    {
        /* Tested function call */
        mission_state_t _return  = mission_step(_state, _event);
        /* Post-condition check */
        CPPTEST_POST_CONDITION_ENUM(mission_state_t, "mission_state_t _return", ( _return ));
    }
}
/* CPPTEST_TEST_CASE_END test_mission_step_8 */

/* CPPTEST_TEST_CASE_BEGIN test_mission_step_9 */
/* CPPTEST_TEST_CASE_CONTEXT mission_state_t mission_step(mission_state_t, mission_event_t) */
void TestSuite_mission_state_c_46377104_test_mission_step_9()
{
    /* Pre-condition initialization */
    /* Initializing argument 1 (state) */ 
    mission_state_t _state  = MISSION_ENGAGED;
    /* Initializing argument 2 (event) */ 
    mission_event_t _event  = MISSION_EVENT_ABORT;
    {
        /* Tested function call */
        mission_state_t _return  = mission_step(_state, _event);
        /* Post-condition check */
        CPPTEST_POST_CONDITION_ENUM(mission_state_t, "mission_state_t _return", ( _return ));
    }
}
/* CPPTEST_TEST_CASE_END test_mission_step_9 */
