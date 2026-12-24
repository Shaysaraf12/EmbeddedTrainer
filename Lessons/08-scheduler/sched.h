#ifndef SCHED_H
#define SCHED_H

#include <stdint.h>

#define MAX_TASKS 4

/* A task is a function that takes nothing and returns nothing. */
typedef void (*task_fn)(void);

#endif
