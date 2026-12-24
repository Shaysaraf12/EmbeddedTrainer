#include <stdio.h>
#include "sched.h"
#include "unity.h"

extern volatile uint32_t ticks;
void scheduler_reset(void);
void SysTick_Handler(void);
uint32_t millis(void);
int scheduler_add(task_fn fn, uint32_t period);
void scheduler_run(void);

static int runs_a, runs_b, runs_c;
static void task_a(void) { runs_a++; }
static void task_b(void) { runs_b++; }
static void task_c(void) { runs_c++; }

void setUp(void)
{
    scheduler_reset();
    ticks = 0;
    runs_a = runs_b = runs_c = 0;
}
void tearDown(void) {}

/* One millisecond passes, then the main loop runs the scheduler once. */
static void run_ms(int ms)
{
    for (int i = 0; i < ms; i++) {
        SysTick_Handler();
        scheduler_run();
    }
}

static void test_tick_counts_milliseconds(void)
{
    SysTick_Handler();
    SysTick_Handler();
    SysTick_Handler();
    TEST_ASSERT_EQUAL_UINT32(3, millis());
}

static void test_add_returns_index(void)
{
    TEST_ASSERT_EQUAL_INT(0, scheduler_add(task_a, 10));
    TEST_ASSERT_EQUAL_INT(1, scheduler_add(task_b, 10));
}

static void test_add_to_full_table(void)
{
    for (int i = 0; i < MAX_TASKS; i++) scheduler_add(task_a, 10);
    TEST_ASSERT_EQUAL_INT(-1, scheduler_add(task_b, 10));
}

static void test_waits_a_full_period(void)
{
    scheduler_add(task_a, 10);
    run_ms(9);
    TEST_ASSERT_EQUAL_INT(0, runs_a);
    run_ms(1);
    TEST_ASSERT_EQUAL_INT(1, runs_a);
}

static void test_runs_every_period(void)
{
    scheduler_add(task_a, 10);
    run_ms(100);
    TEST_ASSERT_EQUAL_INT(10, runs_a);
}

static void test_two_rates(void)
{
    scheduler_add(task_a, 5);
    scheduler_add(task_b, 20);
    run_ms(100);
    TEST_ASSERT_EQUAL_INT(20, runs_a);
    TEST_ASSERT_EQUAL_INT(5, runs_b);
}

static void test_starts_counting_from_now(void)
{
    ticks = 1000;
    scheduler_add(task_a, 10);
    run_ms(9);
    TEST_ASSERT_EQUAL_INT(0, runs_a);
    run_ms(1);
    TEST_ASSERT_EQUAL_INT(1, runs_a);
}

static void test_survives_wraparound(void)
{
    ticks = 0xFFFFFFF0u; /* 16 ms before the counter goes back to 0 */
    scheduler_add(task_a, 10);
    run_ms(100);
    TEST_ASSERT_EQUAL_INT(10, runs_a);
}

/* The demo: three tasks at different rates, for 80 milliseconds. */
#define DEMO_MS 80

int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_tick_counts_milliseconds);
    RUN_TEST(test_add_returns_index);
    RUN_TEST(test_add_to_full_table);
    RUN_TEST(test_waits_a_full_period);
    RUN_TEST(test_runs_every_period);
    RUN_TEST(test_two_rates);
    RUN_TEST(test_starts_counting_from_now);
    RUN_TEST(test_survives_wraparound);
    int failures = UNITY_END();

    /* @WAVE|label|one 0 or 1 per millisecond: 1 when the task ran */
    char a[DEMO_MS + 1] = {0}, b[DEMO_MS + 1] = {0}, c[DEMO_MS + 1] = {0};
    setUp();
    scheduler_add(task_a, 5);
    scheduler_add(task_b, 10);
    scheduler_add(task_c, 25);
    for (int i = 0; i < DEMO_MS; i++) {
        int ra = runs_a, rb = runs_b, rc = runs_c;
        run_ms(1);
        a[i] = runs_a != ra ? '1' : '0';
        b[i] = runs_b != rb ? '1' : '0';
        c[i] = runs_c != rc ? '1' : '0';
    }
    printf("@WAVE|כפתור, כל 5|%s\n", a);
    printf("@WAVE|לד, כל 10|%s\n", b);
    printf("@WAVE|חיישן, כל 25|%s\n", c);
    return failures ? 1 : 0;
}
