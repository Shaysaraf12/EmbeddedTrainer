#include <stdint.h>
#include <stdio.h>
#include "unity.h"

void set_bit(uint8_t *reg, uint8_t n);
void clear_bit(uint8_t *reg, uint8_t n);
void toggle_bit(uint8_t *reg, uint8_t n);
uint8_t read_bit(const uint8_t *reg, uint8_t n);

void setUp(void) {}
void tearDown(void) {}

static void test_set_bit_turns_bit_on(void)
{
    for (uint8_t n = 0; n < 8; n++) {
        uint8_t reg = 0;
        set_bit(&reg, n);
        TEST_ASSERT_EQUAL_HEX8(1u << n, reg);
    }
}

static void test_set_bit_keeps_other_bits(void)
{
    uint8_t reg = 0x81;
    set_bit(&reg, 5);
    TEST_ASSERT_EQUAL_HEX8(0xA1, reg);
    set_bit(&reg, 5);
    TEST_ASSERT_EQUAL_HEX8(0xA1, reg);
}

static void test_clear_bit_turns_bit_off(void)
{
    for (uint8_t n = 0; n < 8; n++) {
        uint8_t reg = 0xFF;
        clear_bit(&reg, n);
        TEST_ASSERT_EQUAL_HEX8(0xFF ^ (1u << n), reg);
    }
}

static void test_clear_bit_already_off(void)
{
    uint8_t reg = 0x81;
    clear_bit(&reg, 3);
    TEST_ASSERT_EQUAL_HEX8(0x81, reg);
}

static void test_toggle_bit_flips_twice(void)
{
    uint8_t reg = 0x0F;
    toggle_bit(&reg, 6);
    TEST_ASSERT_EQUAL_HEX8(0x4F, reg);
    toggle_bit(&reg, 6);
    TEST_ASSERT_EQUAL_HEX8(0x0F, reg);
}

static void test_read_bit_returns_zero_or_one(void)
{
    uint8_t reg = 0xA0;
    for (uint8_t n = 0; n < 8; n++) {
        TEST_ASSERT_EQUAL_HEX8((0xA0 >> n) & 1, read_bit(&reg, n));
    }
}

/* Each step is shown on the board. */
#define STEP(call) do { call; printf("@STEP|%s|%u\n", #call, (unsigned)reg); } while (0)

int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_set_bit_turns_bit_on);
    RUN_TEST(test_set_bit_keeps_other_bits);
    RUN_TEST(test_clear_bit_turns_bit_off);
    RUN_TEST(test_clear_bit_already_off);
    RUN_TEST(test_toggle_bit_flips_twice);
    RUN_TEST(test_read_bit_returns_zero_or_one);
    int failures = UNITY_END();

    uint8_t reg = 0;
    STEP(set_bit(&reg, 0));
    STEP(set_bit(&reg, 3));
    STEP(set_bit(&reg, 5));
    STEP(toggle_bit(&reg, 7));
    STEP(clear_bit(&reg, 3));
    STEP(toggle_bit(&reg, 0));
    return failures ? 1 : 0;
}
