#include <stdio.h>
#include <string.h>
#include "gpio.h"
#include "unity.h"

GPIO_TypeDef fake_gpioa;

void button_init(void);
int button_read(void);
int button_update(void);

void setUp(void)
{
    fake_gpioa.MODER = 0xA8000000;
    fake_gpioa.IDR = 0;
    fake_gpioa.ODR = 0;
    button_init();
}
void tearDown(void) {}

static int first_press; /* tick of the first reported press, counted from 1; 0 if none */

/* Sets the button pin to each '0' or '1' in turn, calls button_update once per
   character (one millisecond), and returns how many presses were reported. */
static int feed(const char *signal)
{
    int presses = 0;
    first_press = 0;
    for (int i = 0; signal[i]; i++) {
        if (signal[i] == '1') fake_gpioa.IDR |= 1u;
        else fake_gpioa.IDR &= ~1u;
        if (button_update()) {
            presses++;
            if (!first_press) first_press = i + 1;
        }
    }
    return presses;
}

static void test_init_makes_pin_0_input(void)
{
    fake_gpioa.MODER = 0xFFFFFFFF;
    button_init();
    TEST_ASSERT_EQUAL_HEX32(0xFFFFFFFC, fake_gpioa.MODER);
}

static void test_read_pressed_and_released(void)
{
    fake_gpioa.IDR = 0x1;
    TEST_ASSERT_EQUAL_INT(1, button_read());
    fake_gpioa.IDR = 0x0;
    TEST_ASSERT_EQUAL_INT(0, button_read());
}

static void test_read_ignores_other_pins(void)
{
    fake_gpioa.IDR = 0xFFFE;
    TEST_ASSERT_EQUAL_INT(0, button_read());
    fake_gpioa.IDR = 0x0021;
    TEST_ASSERT_EQUAL_INT(1, button_read());
}

static void test_press_needs_5_stable_ticks(void)
{
    feed("1111111111");
    TEST_ASSERT_EQUAL_INT(5, first_press);
}

static void test_held_button_counts_once(void)
{
    TEST_ASSERT_EQUAL_INT(1, feed("11111111111111111111111111111111111111111111111111"));
}

static void test_bounce_counts_once(void)
{
    TEST_ASSERT_EQUAL_INT(1, feed("00101101011111111111"));
}

static void test_short_glitch_ignored(void)
{
    TEST_ASSERT_EQUAL_INT(0, feed("0001110000110100000000"));
}

static void test_glitch_while_held_ignored(void)
{
    TEST_ASSERT_EQUAL_INT(1, feed("1111111111" "1110111111111"));
}

static void test_release_not_counted(void)
{
    feed("1111111111");
    TEST_ASSERT_EQUAL_INT(0, feed("0100100000000000"));
}

static void test_second_press_counts(void)
{
    TEST_ASSERT_EQUAL_INT(2, feed("1111111111" "0100100000000000" "1011011111111111"));
}

/* The demo below draws the signals for the scope under the board. */
#define DEMO "00000" "1011001011" "111111111111111" "010010" "0000000000" "101" "111111111111" "00000000"
#define LED (1u << 5)

int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_init_makes_pin_0_input);
    RUN_TEST(test_read_pressed_and_released);
    RUN_TEST(test_read_ignores_other_pins);
    RUN_TEST(test_press_needs_5_stable_ticks);
    RUN_TEST(test_held_button_counts_once);
    RUN_TEST(test_bounce_counts_once);
    RUN_TEST(test_short_glitch_ignored);
    RUN_TEST(test_glitch_while_held_ignored);
    RUN_TEST(test_release_not_counted);
    RUN_TEST(test_second_press_counts);
    int failures = UNITY_END();

    /* @STEP|code|register value|lit LEDs, and @WAVE|label|one 0 or 1 per millisecond */
    char pressed[sizeof DEMO] = {0}, led[sizeof DEMO] = {0};
    int steps = 0;
    setUp();
    printf("@STEP|button_init()|0|0\n");
    for (int i = 0; DEMO[i]; i++) {
        if (DEMO[i] == '1') fake_gpioa.IDR |= 1u;
        else fake_gpioa.IDR &= ~1u;
        int press = button_update() != 0;
        if (press) {
            fake_gpioa.ODR ^= LED;
            if (++steps <= 12)
                printf("@STEP|%d ms: press, toggle LED|%u|%u\n", i + 1,
                       (unsigned)(fake_gpioa.ODR & 0xFF), (unsigned)(fake_gpioa.ODR & 0xFF));
        }
        pressed[i] = press ? '1' : '0';
        led[i] = fake_gpioa.ODR & LED ? '1' : '0';
    }
    printf("@WAVE|כפתור PA0|%s\n", DEMO);
    printf("@WAVE|button_update|%s\n", pressed);
    printf("@WAVE|לד PA5|%s\n", led);
    return failures ? 1 : 0;
}
