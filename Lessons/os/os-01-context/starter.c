#include "cpu.h"

// Prepare a new task: put a frame at the top of its stack, so that the first
// load_context starts it at `entry` with all registers 0.
void task_init(tcb_t *task, uint32_t entry, uint32_t *stack, int words)
{
    // TODO
}

// The running task stops: push the CPU registers as a frame on its stack
void save_context(tcb_t *task)
{
    // TODO
}

// The task starts running again: pop its frame back into the CPU
void load_context(const tcb_t *task)
{
    // TODO
}

// Stop `from` and run `to`
void context_switch(tcb_t *from, tcb_t *to)
{
    // TODO
}
