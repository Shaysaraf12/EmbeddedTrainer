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
    ticks++;
}

// Milliseconds since start
uint32_t millis(void)
{
    return ticks;
}

// Add a task that runs every `period` milliseconds, starting from now.
// Return its index in the table, or -1 if the table is full.
int scheduler_add(task_fn fn, uint32_t period)
{
    if (task_count == MAX_TASKS)
        return -1;
    tasks[task_count].fn = fn;
    tasks[task_count].period = period;
    tasks[task_count].last = millis();
    return task_count++;
}

// Called again and again by the main loop: run every task whose time has come
void scheduler_run(void)
{
    uint32_t now = millis();
    for (int i = 0; i < task_count; i++) {
        if (now - tasks[i].last >= tasks[i].period) {
            tasks[i].last = now;
            tasks[i].fn();
        }
    }
}
