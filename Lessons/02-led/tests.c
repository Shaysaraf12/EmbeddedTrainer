#include <stdio.h>
#include "gpio.h"
#include "unity.h"

GPIO_TypeDef fake_gpioa;

void led_init(void);
void led_on(void);
void led_off(void);
void led_toggle(void);

void setUp(void)
{
    fake_gpioa.MODER = 0xA8000000;
    fake_gpioa.ODR = 0;
}
void tearDown(void) {}

static unsigned mode_of(unsigned pin) { return (fake_gpioa.MODER >> (pin * 2)) & 3u; }

static void test_init_sets_output_mode(void)
{
    led_init();
    TEST_ASSERT_EQUAL_HEX8(1, mode_of(5));
}

static void test_init_clears_old_mode(void)
{
    fake_gpioa.MODER = 0xFFFFFFFF;
    led_init();
    TEST_ASSERT_EQUAL_HEX8(1, mode_of(5));
}

static void test_init_keeps_other_pins(void)
{
    fake_gpioa.MODER = 0xA8000001;
    led_init();
    TEST_ASSERT_EQUAL_HEX32(0xA8000401, fake_gpioa.MODER);
}

static void test_led_on_sets_only_pin_5(void)
{
    fake_gpioa.ODR = 0x81;
    led_on();
    TEST_ASSERT_EQUAL_HEX8(0xA1, fake_gpioa.ODR);
}

static void test_led_off_clears_only_pin_5(void)
{
    fake_gpioa.ODR = 0xFF;
    led_off();
    TEST_ASSERT_EQUAL_HEX8(0xDF, fake_gpioa.ODR);
}

static void test_led_toggle_flips_twice(void)
{
    fake_gpioa.ODR = 0x01;
    led_toggle();
    TEST_ASSERT_EQUAL_HEX8(0x21, fake_gpioa.ODR);
    led_toggle();
    TEST_ASSERT_EQUAL_HEX8(0x01, fake_gpioa.ODR);
}

/* A LED is lit only when its pin is an output and its ODR bit is 1. */
static unsigned lit_leds(void)
{
    unsigned lit = 0;
    for (unsigned pin = 0; pin < 8; pin++)
        if (mode_of(pin) == 1) lit |= fake_gpioa.ODR & (1u << pin);
    return lit;
}

/* @STEP|code|register value|lit LEDs|note */
#define STEP(call) do { call; \
    printf("@STEP|%s|%u|%u|PA5 mode = %u%u\n", #call, (unsigned)(fake_gpioa.ODR & 0xFF), \
           lit_leds(), mode_of(5) >> 1, mode_of(5) & 1); } while (0)

int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_init_sets_output_mode);
    RUN_TEST(test_init_clears_old_mode);
    RUN_TEST(test_init_keeps_other_pins);
    RUN_TEST(test_led_on_sets_only_pin_5);
    RUN_TEST(test_led_off_clears_only_pin_5);
    RUN_TEST(test_led_toggle_flips_twice);
    int failures = UNITY_END();

    setUp();
    STEP(led_on());
    STEP(led_init());
    STEP(led_off());
    STEP(led_toggle());
    return failures ? 1 : 0;
}
