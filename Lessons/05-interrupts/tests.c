#include <stdio.h>
#include "irq.h"
#include "unity.h"

EXTI_TypeDef fake_exti;
NVIC_Type fake_nvic;

static int irq_enabled = 1, disable_calls = 0, enable_calls = 0;
void __disable_irq(void) { irq_enabled = 0; disable_calls++; }
void __enable_irq(void) { irq_enabled = 1; enable_calls++; }

void button_irq_init(void);
void EXTI0_IRQHandler(void);
uint32_t take_presses(void);

void setUp(void)
{
    fake_exti = (EXTI_TypeDef){0};
    fake_nvic = (NVIC_Type){0};
    for (int i = 0; i < 10 && take_presses(); i++) {} /* start every test from 0 presses */
    irq_enabled = 1;
    disable_calls = enable_calls = 0;
}
void tearDown(void) {}

/* The hardware: line 0 fires and the CPU runs the handler. */
static void fire(void)
{
    fake_exti.PR = 1u;
    EXTI0_IRQHandler();
}

static void test_init_rising_edge(void)
{
    fake_exti.RTSR = 0x04;
    button_irq_init();
    TEST_ASSERT_EQUAL_HEX8(0x05, fake_exti.RTSR);
}

static void test_init_unmasks_line_0(void)
{
    fake_exti.IMR = 0x10;
    button_irq_init();
    TEST_ASSERT_EQUAL_HEX8(0x11, fake_exti.IMR);
}

static void test_init_enables_in_nvic(void)
{
    button_irq_init();
    TEST_ASSERT_EQUAL_INT(1, (fake_nvic.ISER >> EXTI0_IRQn) & 1u);
}

static void test_handler_counts_presses(void)
{
    fire();
    fire();
    fire();
    TEST_ASSERT_EQUAL_UINT32(3, take_presses());
}

/* PR clears the bits you write 1 to, so the test looks at the value the handler wrote. */
static void test_handler_writes_1_to_its_bit_only(void)
{
    fake_exti.PR = 0x09; /* lines 0 and 3 are waiting */
    EXTI0_IRQHandler();
    TEST_ASSERT_EQUAL_HEX8(0x01, fake_exti.PR);
}

static void test_handler_ignores_other_lines(void)
{
    fake_exti.PR = 0x08; /* only line 3 is waiting */
    EXTI0_IRQHandler();
    TEST_ASSERT_EQUAL_UINT32(0, take_presses());
}

static void test_take_starts_again_from_0(void)
{
    fire();
    fire();
    TEST_ASSERT_EQUAL_UINT32(2, take_presses());
    TEST_ASSERT_EQUAL_UINT32(0, take_presses());
}

static void test_take_turns_interrupts_off(void)
{
    take_presses();
    TEST_ASSERT_EQUAL_INT(1, disable_calls);
}

static void test_take_turns_interrupts_back_on(void)
{
    take_presses();
    TEST_ASSERT_EQUAL_INT(1, enable_calls);
    TEST_ASSERT_EQUAL_INT(1, irq_enabled);
}

/* The demo: a button with clean presses, and a main loop that checks every 8 ms. */
#define BUTTON "00011111100000000001111110000000000111111000000000"
#define LED (1u << 5)
static uint32_t odr;

int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_init_rising_edge);
    RUN_TEST(test_init_unmasks_line_0);
    RUN_TEST(test_init_enables_in_nvic);
    RUN_TEST(test_handler_counts_presses);
    RUN_TEST(test_handler_writes_1_to_its_bit_only);
    RUN_TEST(test_handler_ignores_other_lines);
    RUN_TEST(test_take_starts_again_from_0);
    RUN_TEST(test_take_turns_interrupts_off);
    RUN_TEST(test_take_turns_interrupts_back_on);
    int failures = UNITY_END();

    /* @STEP|code|register value|lit LEDs, and @WAVE|label|one 0 or 1 per millisecond */
    char irq[sizeof BUTTON] = {0}, led[sizeof BUTTON] = {0};
    setUp();
    button_irq_init();
    int enabled = (fake_exti.RTSR & 1u) && (fake_exti.IMR & 1u) && ((fake_nvic.ISER >> EXTI0_IRQn) & 1u);
    int steps = 0;
    for (int i = 0; BUTTON[i]; i++) {
        int rising = BUTTON[i] == '1' && (i == 0 || BUTTON[i - 1] == '0');
        irq[i] = '0';
        if (rising && enabled) {
            fire();
            fake_exti.PR = 0;
            irq[i] = '1';
        }
        if (i % 8 == 7) {
            uint32_t n = take_presses();
            for (uint32_t k = 0; k < n && k < 100; k++) odr ^= LED;
            if (n && ++steps <= 10)
                printf("@STEP|%d ms: take_presses() = %u|%u|%u\n", i + 1, (unsigned)n, (unsigned)odr, (unsigned)odr);
        }
        led[i] = odr & LED ? '1' : '0';
    }
    printf("@WAVE|כפתור PA0|%s\n", BUTTON);
    printf("@WAVE|EXTI0_IRQHandler|%s\n", irq);
    printf("@WAVE|לד PA5|%s\n", led);
    return failures ? 1 : 0;
}
