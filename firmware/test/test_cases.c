/* Seven documented test cases with concrete inputs and expected results.
 * Mirrors docs/TEST_CASES.md. */
#include "unity.h"
#include <math.h>
#include "stanley.h"
#include "lqr.h"
#include "pedal_map.h"
#include "cycle_monitor.h"

void setUp(void) {}
void tearDown(void) {}

/* TC-1  Stanley law: cte=1 m at 10 m/s, k=2.5, no heading error
 *       -> atan(2.5/10.1) = 0.24265 rad */
void test_tc1_stanley_crosstrack_term(void)
{
    stanley_t s;
    stanley_init(&s, 2.5f, 0.6f, 0.1f);
    TEST_ASSERT_FLOAT_WITHIN(1e-4f, 0.24265f, stanley_step(&s, 0.0f, 1.0f, 10.0f));
}

/* TC-2  Stanley clamp: large error at low speed saturates at max_steer 0.6 rad;
 *       zero error commands exactly zero */
void test_tc2_stanley_clamp_and_zero(void)
{
    stanley_t s;
    stanley_init(&s, 2.5f, 0.6f, 0.1f);
    TEST_ASSERT_EQUAL_FLOAT(0.6f, stanley_step(&s, 0.5f, 5.0f, 2.0f));
    TEST_ASSERT_EQUAL_FLOAT(-0.6f, stanley_step(&s, -0.5f, -5.0f, 2.0f));
    TEST_ASSERT_FLOAT_WITHIN(1e-6f, 0.0f, stanley_step(&s, 0.0f, 0.0f, 10.0f));
}

/* TC-3  LQR gain: x=[2,0], K=[4.0, 2.8] -> raw u=-8, clamped to u_min=-5 */
void test_tc3_lqr_output_and_saturation(void)
{
    lqr_t l;
    lqr_init(&l, 4.0f, 2.8f, -5.0f, 5.0f);
    TEST_ASSERT_EQUAL_FLOAT(-5.0f, lqr_step(&l, 2.0f, 0.0f));      /* saturated */
    TEST_ASSERT_FLOAT_WITHIN(1e-5f, -2.0f, lqr_step(&l, 0.5f, 0.0f)); /* linear */
}

/* TC-4  SIL closed loop: 2 m initial error on the double-integrator plant,
 *       1 kHz for 3 s -> |e| < 0.05 m (critically-damped-ish, ζ=0.7, ωn=2) */
void test_tc4_lqr_closed_loop_convergence(void)
{
    lqr_t l;
    lqr_init(&l, 4.0f, 2.8f, -5.0f, 5.0f);
    float e = 2.0f, ed = 0.0f;
    for (int i = 0; i < 3000; i++) {
        const float u = lqr_step(&l, e, ed);
        lqr_plant_step(&e, &ed, u, 0.001f);
    }
    TEST_ASSERT_FLOAT_WITHIN(0.05f, 0.0f, e);
}

/* TC-5  Pedal map: 4% is inside the 5% deadband -> 0 Nm; 52.5% -> exactly
 *       150 Nm (half of 300); 100% -> 300 Nm */
void test_tc5_pedal_deadband_and_scaling(void)
{
    pedal_map_t p;
    pedal_init(&p, 5.0f, 300.0f, 1200.0f);
    TEST_ASSERT_EQUAL_FLOAT(0.0f, pedal_to_torque(&p, 4.0f, 0.0f));
    TEST_ASSERT_FLOAT_WITHIN(1e-3f, 150.0f, pedal_to_torque(&p, 52.5f, 0.0f));
    TEST_ASSERT_FLOAT_WITHIN(1e-3f, 300.0f, pedal_to_torque(&p, 100.0f, 0.0f));
}

/* TC-6  Brake priority: gas 80% + brake 50% -> negative torque -568.42 Nm
 *       (brake path wins; (50-5)/95 * 1200) */
void test_tc6_pedal_brake_overrides_gas(void)
{
    pedal_map_t p;
    pedal_init(&p, 5.0f, 300.0f, 1200.0f);
    TEST_ASSERT_FLOAT_WITHIN(0.01f, -568.421f, pedal_to_torque(&p, 80.0f, 50.0f));
}

/* TC-7  Cycle monitor (1 kHz ISR, 800 µs budget): 999 cycles at 620 µs and
 *       one 850 µs spike -> WCET 850, exactly 1 overrun, average 620 µs */
void test_tc7_cycle_monitor_wcet_and_overrun(void)
{
    cycle_mon_t m;
    cyc_init(&m, 800);
    for (int i = 0; i < 999; i++)
        TEST_ASSERT_EQUAL_INT(1, cyc_report(&m, 620));
    TEST_ASSERT_EQUAL_INT(0, cyc_report(&m, 850));
    TEST_ASSERT_EQUAL_UINT32(850, m.wcet_us);
    TEST_ASSERT_EQUAL_UINT32(1, m.overruns);
    TEST_ASSERT_EQUAL_UINT32(1000, m.cycles);
    TEST_ASSERT_EQUAL_UINT32(620, cyc_avg_us(&m));
}
