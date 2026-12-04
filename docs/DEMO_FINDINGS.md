# Intentional demo findings

This repository is a sales demonstration built for a meeting with Skapion.
The application code contains a small number of **intentional, seeded defects**
so the toolchain can be shown doing its job end to end: static analysis flags
them, unit tests fail on them, and coverage shows what the tests exercise.

All findings are marked with `DEMO FINDING n` comments in the source.

| # | Location | Defect | Where it surfaces |
|---|----------|--------|-------------------|
| 1 | `firmware/app/sensor_health.c`, `sensor_check_range` | Comparison through unsigned casts: a valid negative reading inside a mixed-sign range wraps to a huge unsigned value and is rejected | Unit test `test_negative_value_rejected` (red) |
| 2 | `firmware/app/target_tracker.c`, `track_update` | `quality` field is never written; callers read uninitialized memory | Unit test `test_quality_within_bounds` (red) |
| 3 | `firmware/app/threat_eval.c`, `threat_time_to_closest` | Unguarded division by the closing speed: zero speed produces infinity | Unit test `test_time_to_closest_finite_for_zero_speed` (red) |
| 4 | `firmware/app/mission_state.c`, `mission_step` | `switch` without a `default` clause: unknown event values are silently ignored | MISRA C 2023 Rule 16.4 static violation; covered by the (green) `test_mission_unknown_event_stays` test |

In addition, the auto-generated Parasoft test suites exercise robustness paths
(for example `sensor_all_healthy` with a NULL array), which produce runtime
exceptions in the test run.

## What the tools actually report in the shipped state

- MISRA C 2023 static analysis: 23 violations across 4 rule IDs: Rule 16.4
  (missing switch default) and Rule 16.1 on the mission state machine switch,
  which is finding 4, one Rule 10.8 composite-expression cast in
  `target_tracker.c`, and 20 DIR 4.6 advisories about using `float`.
- Unit tests: 93 executed, 88 passed, 5 failed (the 3 red finding tests plus
  2 auto-generated robustness tests that hit runtime exceptions on NULL input).
- Line coverage: 97% (102 of 105 lines).

## Suggested live-demo flow

1. Run the pipeline: five tests fail, and the MISRA report shows violations
   including Rule 16.4 on the mission state machine.
2. Fix finding 1 (replace the unsigned casts with a plain signed comparison).
3. Re-run: the test turns green, coverage stays high, the SBOM is regenerated
   and published to Nexus unchanged.

The fixes are intentionally left as an exercise; the repository ships in the
"broken" state so the audience sees the tools detect real problems.
