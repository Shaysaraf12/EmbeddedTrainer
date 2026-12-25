#include "sched.h"

// Milliseconds since start. Not static, so the tests can move the clock.
volatile uint32_t ticks = 0;

typedef struct {
    task_fn fn;      // what to run
    uint32_t period; // how often, in milliseconds
    uint32_t last;   // when it last ran
} task_t;

static task_t tasks[MAX_TASKS];
static int task_count = 0;

// Ready: empty the table (the tests call it before each test)
void scheduler_reset(void)
{
    task_count = 0;
}

// The SysTick timer interrupt runs this once every millisecond
void SysTick_Handler(void)
{
    // TODO
}

// Milliseconds since start
uint32_t millis(void)
{
    // TODO
    return 0;
}

// Add a task that runs every `period` milliseconds, starting from now.
// Return its index in the table, or -1 if the table is full.
int scheduler_add(task_fn fn, uint32_t period)
{
    // TODO
    return -1;
}

// Called again and again by the main loop: run every task whose time has come
void scheduler_run(void)
{
    // TODO
}
