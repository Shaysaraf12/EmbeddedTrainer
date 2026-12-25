#ifndef CPU_H
#define CPU_H

#include <stdint.h>

/* A tiny pretend CPU: four general registers, the program counter and the stack pointer. */
typedef struct {
    uint32_t r[4];  /* general registers: the task's working values */
    uint32_t pc;    /* program counter: the address of the next instruction */
    uint32_t *sp;   /* stack pointer: the top of the running task's stack */
} cpu_t;

/* What is saved on a task's stack when it stops running. */
typedef struct {
    uint32_t r[4];
    uint32_t pc;
} frame_t;

/* Task control block: everything the OS keeps about a task that is not running. */
typedef struct {
    uint32_t *sp;      /* where its saved frame is, on its own stack */
    const char *name;
} tcb_t;

extern cpu_t fake_cpu;
#define CPU (&fake_cpu)

#endif
