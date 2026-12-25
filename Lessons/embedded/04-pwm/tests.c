#include <stdio.h>
#include "tim.h"
#include "unity.h"

TIM_TypeDef fake_tim2;

void timer_init(uint32_t tick_hz, uint32_t period);
void pwm_set_duty(uint32_t percent);
int pwm_level(void);

void setUp(void)
{
    fake_tim2 = (TIM_TypeDef){0};
}
void tearDown(void) {}

/* What the hardware does on every tick: count up, and after ARR go back to 0. */
static void tick(void)
{
    if (fake_tim2.CNT >= fake_tim2.ARR) fake_tim2.CNT = 0;
    else fake_tim2.CNT++;
}

/* Runs the timer for `ticks` ticks from 0 and counts how many of them the output was high. */
static int high_ticks(int ticks)
{
    int high = 0;
    fake_tim2.CNT = 0;
    for (int i = 0; i < ticks; i++) {
        high += pwm_level() != 0;
        tick();
    }
    return high;
}

static void test_prescaler_divides_clock(void)
{
    timer_init(1000000, 100);
    TEST_ASSERT_EQUAL_UINT32(15, fake_tim2.PSC);
}

static void test_period_sets_arr(void)
{
    timer_init(1000000, 100);
    TEST_ASSERT_EQUAL_UINT32(99, fake_tim2.ARR);
}

static void test_init_starts_timer(void)
{
    fake_tim2.CR1 = 0x80;
    timer_init(1000000, 100);
    TEST_ASSERT_EQUAL_HEX8(0x81, fake_tim2.CR1);
}

static void test_duty_half(void)
{
    timer_init(1000000, 100);
    pwm_set_duty(50);
    TEST_ASSERT_EQUAL_UINT32(50, fake_tim2.CCR1);
}

static void test_duty_short_period(void)
{
    timer_init(1000000, 20);
    pwm_set_duty(25);
    TEST_ASSERT_EQUAL_UINT32(5, fake_tim2.CCR1);
}

static void test_duty_over_100_is_full(void)
{
    timer_init(1000000, 100);
    pwm_set_duty(150);
    TEST_ASSERT_EQUAL_UINT32(100, fake_tim2.CCR1);
}

static void test_level_compares_counter(void)
{
    fake_tim2.CCR1 = 5;
    fake_tim2.CNT = 4;
    TEST_ASSERT_EQUAL_INT(1, pwm_level());
    fake_tim2.CNT = 5;
    TEST_ASSERT_EQUAL_INT(0, pwm_level());
}

static void test_quarter_duty_high_25_ticks(void)
{
    timer_init(1000000, 100);
    pwm_set_duty(25);
    TEST_ASSERT_EQUAL_INT(25, high_ticks(100));
}

static void test_full_duty_always_on(void)
{
    timer_init(1000000, 20);
    pwm_set_duty(100);
    TEST_ASSERT_EQUAL_INT(20, high_ticks(20));
}

/* @STEP|code|register value|lit LEDs|note|brightness, and @WAVE|label|one 0 or 1 per tick */
static void wave(uint32_t percent)
{
    char bits[81] = {0};
    pwm_set_duty(percent);
    fake_tim2.CNT = 0;
    for (int i = 0; i < 80; i++) {
        bits[i] = pwm_level() ? '1' : '0';
        tick();
    }
    printf("@WAVE|%u%%|%s\n", (unsigned)percent, bits);
}

static void step(uint32_t percent)
{
    pwm_set_duty(percent);
    int high = fake_tim2.ARR < 1000 ? high_ticks((int)fake_tim2.ARR + 1) : 0;
    int brightness = fake_tim2.ARR < 1000 ? high * 100 / ((int)fake_tim2.ARR + 1) : 0;
    printf("@STEP|pwm_set_duty(%u)|%u|%u|CCR1 = %u, LED on %d of %u ticks|%d\n", (unsigned)percent,
           (unsigned)(fake_tim2.CCR1 & 0xFF), brightness ? 1u << 5 : 0u, (unsigned)fake_tim2.CCR1,
           high, (unsigned)fake_tim2.ARR + 1, brightness);
}

int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_prescaler_divides_clock);
    RUN_TEST(test_period_sets_arr);
    RUN_TEST(test_init_starts_timer);
    RUN_TEST(test_duty_half);
    RUN_TEST(test_duty_short_period);
    RUN_TEST(test_duty_over_100_is_full);
    RUN_TEST(test_level_compares_counter);
    RUN_TEST(test_quarter_duty_high_25_ticks);
    RUN_TEST(test_full_duty_always_on);
    int failures = UNITY_END();

    setUp();
    timer_init(1000000, 20);
    step(0);
    step(25);
    step(50);
    step(75);
    step(100);
    wave(25);
    wave(50);
    wave(75);
    return failures ? 1 : 0;
}
