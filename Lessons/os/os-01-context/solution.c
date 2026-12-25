#include "cpu.h"

// Prepare a new task: put a frame at the top of its stack, so that the first
// load_context starts it at `entry` with all registers 0.
void task_init(tcb_t *task, uint32_t entry, uint32_t *stack, int words)
{
    frame_t *frame = (frame_t *)(stack + words) - 1;
    for (int i = 0; i < 4; i++)
        frame->r[i] = 0;
    frame->pc = entry;
    task->sp = (uint32_t *)frame;
}

// The running task stops: push the CPU registers as a frame on its stack
void save_context(tcb_t *task)
{
    frame_t *frame = (frame_t *)CPU->sp - 1;
    for (int i = 0; i < 4; i++)
        frame->r[i] = CPU->r[i];
    frame->pc = CPU->pc;
    task->sp = (uint32_t *)frame;
}

// The task starts running again: pop its frame back into the CPU
void load_context(const tcb_t *task)
{
    frame_t *frame = (frame_t *)task->sp;
    for (int i = 0; i < 4; i++)
        CPU->r[i] = frame->r[i];
    CPU->pc = frame->pc;
    CPU->sp = (uint32_t *)(frame + 1);
}

// Stop `from` and run `to`
void context_switch(tcb_t *from, tcb_t *to)
{
    save_context(from);
    load_context(to);
}
