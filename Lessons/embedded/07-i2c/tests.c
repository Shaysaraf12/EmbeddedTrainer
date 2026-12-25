#include <stdio.h>
#include <string.h>
#include "i2c.h"
#include "unity.h"

int i2c_read_regs(uint8_t addr, uint8_t reg, uint8_t *buf, int len);
int16_t temp_raw(void);
int temp_centi(int16_t raw);

/* A pretend temperature sensor at address 0x48, with 16 registers. */
#define DEVICE 0x48
static uint8_t regs[16];
static int present;
static enum { IDLE, ADDRESS, WRITING, READING, IGNORED } state;
static int pointer_set;
static uint8_t pointer;

/* Everything that happened on the bus, as text, and for the board. */
static char bus[600];
static int events, record;
static void note(const char *text, int value, const char *what)
{
    if (strlen(bus) + strlen(text) + 2 < sizeof bus) {
        if (bus[0]) strcat(bus, " ");
        strcat(bus, text);
    }
    if (record && ++events <= 12) {
        unsigned v = value < 0 ? 0 : (unsigned)value;
        printf("@STEP|%s|%u|%u|%s\n", text, v, v, what);
    }
}

void i2c_start(void)
{
    state = ADDRESS;
    note("START", -1, "begin a conversation");
}

void i2c_stop(void)
{
    state = IDLE;
    note("STOP", -1, "end the conversation");
}

int i2c_write(uint8_t byte)
{
    int ack = 0;
    if (state == ADDRESS) {
        if (present && (byte >> 1) == DEVICE) {
            state = (byte & 1) ? READING : WRITING;
            pointer_set = 0;
            ack = 1;
        } else {
            state = IGNORED;
        }
    } else if (state == WRITING) {
        if (!pointer_set) { pointer = byte & 15; pointer_set = 1; }
        else regs[pointer++ & 15] = byte;
        ack = 1;
    }
    char text[24];
    snprintf(text, sizeof text, "0x%02X", byte);
    note(text, byte, ack ? "the device answered ACK" : "no answer: NACK");
    return ack;
}

uint8_t i2c_read(int ack)
{
    uint8_t byte = state == READING ? regs[pointer++ & 15] : 0xFF;
    char text[24];
    snprintf(text, sizeof text, ack ? "read(ack)" : "read(nack)");
    note(text, byte, ack ? "got a byte, we answer ACK: send more" : "got a byte, we answer NACK: that's enough");
    return byte;
}

void setUp(void)
{
    memset(regs, 0, sizeof regs);
    present = 1;
    state = IDLE;
    bus[0] = 0;
    for (int i = 0; i < 16; i++) regs[i] = (uint8_t)(0xA0 + i);
}
void tearDown(void) {}

/* The beginning of the bus log, n characters long */
static const char *start_of_bus(size_t n)
{
    static char text[sizeof bus];
    strncpy(text, bus, n);
    text[n < strlen(bus) ? n : strlen(bus)] = 0;
    return text;
}

static void test_write_address_first(void)
{
    uint8_t buf[3];
    i2c_read_regs(0x48, 0x05, buf, 3);
    TEST_ASSERT_EQUAL_STRING("START 0x90", start_of_bus(10));
}

static void test_then_register_number(void)
{
    uint8_t buf[3];
    i2c_read_regs(0x48, 0x05, buf, 3);
    TEST_ASSERT_EQUAL_STRING("START 0x90 0x05", start_of_bus(15));
}

static void test_restart_in_read_mode(void)
{
    uint8_t buf[3];
    i2c_read_regs(0x48, 0x05, buf, 3);
    TEST_ASSERT_EQUAL_STRING("START 0x90 0x05 START 0x91", start_of_bus(26));
}

static void test_ack_all_but_last_then_stop(void)
{
    uint8_t buf[3];
    i2c_read_regs(0x48, 0x05, buf, 3);
    TEST_ASSERT_EQUAL_STRING("START 0x90 0x05 START 0x91 read(ack) read(ack) read(nack) STOP", bus);
}

static void test_returns_the_bytes(void)
{
    uint8_t buf[3] = {0};
    TEST_ASSERT_EQUAL_INT(0, i2c_read_regs(0x48, 0x05, buf, 3));
    TEST_ASSERT_EQUAL_HEX8(0xA5, buf[0]);
    TEST_ASSERT_EQUAL_HEX8(0xA6, buf[1]);
    TEST_ASSERT_EQUAL_HEX8(0xA7, buf[2]);
}

static void test_missing_device(void)
{
    uint8_t buf[2];
    present = 0;
    TEST_ASSERT_EQUAL_INT(-1, i2c_read_regs(0x48, 0x00, buf, 2));
    TEST_ASSERT_EQUAL_STRING("START 0x90 STOP", bus);
}

static void test_temp_positive(void)
{
    regs[0] = 0x19;
    regs[1] = 0x00;
    TEST_ASSERT_EQUAL_INT(400, temp_raw());
}

static void test_temp_with_fraction(void)
{
    regs[0] = 0x19;
    regs[1] = 0x40;
    TEST_ASSERT_EQUAL_INT(404, temp_raw());
}

static void test_temp_negative(void)
{
    regs[0] = 0xF6;
    regs[1] = 0x00;
    TEST_ASSERT_EQUAL_INT(-160, temp_raw());
}

static void test_centi(void)
{
    TEST_ASSERT_EQUAL_INT(2500, temp_centi(400));
    TEST_ASSERT_EQUAL_INT(2525, temp_centi(404));
    TEST_ASSERT_EQUAL_INT(-1000, temp_centi(-160));
}

int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_write_address_first);
    RUN_TEST(test_then_register_number);
    RUN_TEST(test_restart_in_read_mode);
    RUN_TEST(test_ack_all_but_last_then_stop);
    RUN_TEST(test_returns_the_bytes);
    RUN_TEST(test_missing_device);
    RUN_TEST(test_temp_positive);
    RUN_TEST(test_temp_with_fraction);
    RUN_TEST(test_temp_negative);
    RUN_TEST(test_centi);
    int failures = UNITY_END();

    /* The demo: read the temperature once, and show every step on the bus. */
    setUp();
    regs[0] = 0x19;
    regs[1] = 0x40;
    record = 1;
    int16_t raw = temp_raw();
    record = 0;
    int c = temp_centi(raw);
    printf("@STEP|temp_raw() = %d|%u|0|temp_centi = %d, %d.%02d degrees\n", raw, (unsigned)(raw & 0xFF), c,
           c / 100, (c < 0 ? -c : c) % 100);
    return failures ? 1 : 0;
}
