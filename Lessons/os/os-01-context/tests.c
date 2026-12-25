#include <stdio.h>
#include <string.h>
#include "cpu.h"
#include "unity.h"

cpu_t fake_cpu;

void task_init(tcb_t *task, uint32_t entry, uint32_t *stack, int words);
void save_context(tcb_t *task);
void load_context(const tcb_t *task);
void context_switch(tcb_t *from, tcb_t *to);

/* Each stack has guard words on both sides, to catch writes outside it. */
#define WORDS 16
#define GUARDS 8
#define GUARD 0xDEADBEEFu
static uint32_t mem_a[WORDS + 2 * GUARDS], mem_b[WORDS + 2 * GUARDS];
static uint32_t *const stack_a = mem_a + GUARDS, *const stack_b = mem_b + GUARDS;
static tcb_t task_a, task_b;

void setUp(void)
{
    for (int i = 0; i < WORDS + 2 * GUARDS; i++) mem_a[i] = mem_b[i] = GUARD;
    fake_cpu = (cpu_t){0};
    /* Until something is saved, each task points at a frame of guard words. */
    task_a = (tcb_t){stack_a + WORDS - 5, "A"};
    task_b = (tcb_t){stack_b + WORDS - 5, "B"};
}

/* True if no word around the stack was changed */
static int guards_intact(const uint32_t *mem)
{
    for (int i = 0; i < GUARDS; i++)
        if (mem[i] != GUARD || mem[GUARDS + WORDS + i] != GUARD) return 0;
    return 1;
}
void tearDown(void) {}

/* How many words below the top of the stack sp points to */
static int depth(const uint32_t *stack, const uint32_t *sp) { return (int)(stack + WORDS - sp); }

static void set_cpu(uint32_t r0, uint32_t r1, uint32_t r2, uint32_t r3, uint32_t pc, uint32_t *sp)
{
    fake_cpu = (cpu_t){{r0, r1, r2, r3}, pc, sp};
}

static void test_init_puts_one_frame_on_top(void)
{
    task_a.sp = 0;
    task_init(&task_a, 0x100, stack_a, WORDS);
    TEST_ASSERT_EQUAL_INT(5, depth(stack_a, task_a.sp));
}

static void test_init_frame_starts_at_entry(void)
{
    task_init(&task_a, 0x100, stack_a, WORDS);
    TEST_ASSERT_EQUAL_HEX32(0x100, stack_a[WORDS - 1]);
    TEST_ASSERT_EQUAL_HEX32(0, stack_a[WORDS - 5]);
    TEST_ASSERT_EQUAL_HEX32(0, stack_a[WORDS - 2]);
}

static void test_load_starts_a_new_task(void)
{
    task_init(&task_a, 0x100, stack_a, WORDS);
    set_cpu(9, 9, 9, 9, 0x999, 0);
    load_context(&task_a);
    TEST_ASSERT_EQUAL_HEX32(0x100, fake_cpu.pc);
    TEST_ASSERT_EQUAL_UINT32(0, fake_cpu.r[0]);
    TEST_ASSERT_EQUAL_UINT32(0, fake_cpu.r[3]);
}

static void test_load_pops_the_frame(void)
{
    task_init(&task_a, 0x100, stack_a, WORDS);
    load_context(&task_a);
    TEST_ASSERT_EQUAL_INT(0, depth(stack_a, fake_cpu.sp));
}

static void test_save_pushes_registers(void)
{
    set_cpu(11, 22, 33, 44, 0x120, stack_a + WORDS);
    save_context(&task_a);
    TEST_ASSERT_EQUAL_INT(5, depth(stack_a, task_a.sp));
    TEST_ASSERT_EQUAL_UINT32(11, stack_a[WORDS - 5]);
    TEST_ASSERT_EQUAL_UINT32(44, stack_a[WORDS - 2]);
    TEST_ASSERT_EQUAL_HEX32(0x120, stack_a[WORDS - 1]);
}

static void test_save_stays_inside_the_stack(void)
{
    set_cpu(1, 2, 3, 4, 0x120, stack_a + WORDS);
    save_context(&task_a);
    TEST_ASSERT_EQUAL_INT(1, guards_intact(mem_a));
    TEST_ASSERT_EQUAL_HEX32(GUARD, stack_a[WORDS - 6]);
}

static void test_save_then_load_gives_back_everything(void)
{
    set_cpu(5, 6, 7, 8, 0x134, stack_a + WORDS - 3);
    save_context(&task_a);
    set_cpu(0, 0, 0, 0, 0, 0);
    load_context(&task_a);
    TEST_ASSERT_EQUAL_UINT32(5, fake_cpu.r[0]);
    TEST_ASSERT_EQUAL_UINT32(8, fake_cpu.r[3]);
    TEST_ASSERT_EQUAL_HEX32(0x134, fake_cpu.pc);
    TEST_ASSERT_EQUAL_INT(3, depth(stack_a, fake_cpu.sp));
}

static void test_switch_starts_the_other_task(void)
{
    task_init(&task_b, 0x200, stack_b, WORDS);
    set_cpu(3, 0, 0, 0, 0x10C, stack_a + WORDS);
    context_switch(&task_a, &task_b);
    TEST_ASSERT_EQUAL_HEX32(0x200, fake_cpu.pc);
    TEST_ASSERT_EQUAL_INT(0, depth(stack_b, fake_cpu.sp));
}

static void test_switch_back_resumes(void)
{
    task_init(&task_b, 0x200, stack_b, WORDS);
    set_cpu(3, 0, 0, 0, 0x10C, stack_a + WORDS);
    context_switch(&task_a, &task_b);
    fake_cpu.r[0] = 77;
    fake_cpu.pc = 0x208;
    context_switch(&task_b, &task_a);
    TEST_ASSERT_EQUAL_UINT32(3, fake_cpu.r[0]);
    TEST_ASSERT_EQUAL_HEX32(0x10C, fake_cpu.pc);
}

/* The demo: two tasks that count in r0, one instruction per tick, switching every 4 ticks. */
#define TICKS 24

int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_init_puts_one_frame_on_top);
    RUN_TEST(test_init_frame_starts_at_entry);
    RUN_TEST(test_load_starts_a_new_task);
    RUN_TEST(test_load_pops_the_frame);
    RUN_TEST(test_save_pushes_registers);
    RUN_TEST(test_save_stays_inside_the_stack);
    RUN_TEST(test_save_then_load_gives_back_everything);
    RUN_TEST(test_switch_starts_the_other_task);
    RUN_TEST(test_switch_back_resumes);
    int failures = UNITY_END();

    /* @STEP|code|register value|lit LEDs|note, and @WAVE|label|1 while the task runs */
    char run_a[TICKS + 1] = {0}, run_b[TICKS + 1] = {0};
    setUp();
    task_init(&task_a, 0x100, stack_a, WORDS);
    task_init(&task_b, 0x200, stack_b, WORDS);
    load_context(&task_a);
    tcb_t *current = &task_a, *other = &task_b;
    int steps = 0;
    for (int t = 0; t < TICKS; t++) {
        int is_a = fake_cpu.pc >= 0x100 && fake_cpu.pc < 0x200;
        run_a[t] = is_a ? '1' : '0';
        run_b[t] = is_a ? '0' : '1';
        fake_cpu.r[0]++;     /* the instruction: count */
        fake_cpu.pc += 4;
        if (t % 4 == 3 && t < TICKS - 1) {
            uint32_t was = fake_cpu.r[0];
            context_switch(current, other);
            tcb_t *swap = current; current = other; other = swap;
            if (++steps <= 10)
                printf("@STEP|switch to %s|%u|%u|%s stopped at r0 = %u. %s goes on: r0 = %u, pc = 0x%X\n",
                       current->name, (unsigned)(fake_cpu.r[0] & 0xFF), (unsigned)(fake_cpu.r[0] & 0xFF),
                       other->name, (unsigned)was, current->name, (unsigned)fake_cpu.r[0], (unsigned)fake_cpu.pc);
        }
    }
    printf("@WAVE|משימה A|%s\n", run_a);
    printf("@WAVE|משימה B|%s\n", run_b);
    return failures ? 1 : 0;
}
