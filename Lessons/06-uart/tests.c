#include <stdio.h>
#include <string.h>
#include "uart.h"
#include "unity.h"

#define RX_SIZE 8

USART_TypeDef fake_usart2;
extern uint8_t rx_buf[RX_SIZE];
extern volatile uint8_t rx_head, rx_tail;

void uart_init(uint32_t baud);
int rx_put(uint8_t byte);
void USART2_IRQHandler(void);
int uart_read(uint8_t *byte);

void setUp(void)
{
    fake_usart2 = (USART_TypeDef){0};
    memset(rx_buf, 0, sizeof rx_buf);
    rx_head = rx_tail = 0;
}
void tearDown(void) {}

/* The hardware: a byte arrives, RXNE turns on, and the CPU runs the handler. */
static void receive(uint8_t byte)
{
    fake_usart2.DR = byte;
    fake_usart2.SR |= USART_SR_RXNE;
    USART2_IRQHandler();
    fake_usart2.SR &= ~USART_SR_RXNE; /* reading DR clears RXNE */
}

/* Reads everything in the buffer into a string, at most 20 bytes. */
static const char *read_all(void)
{
    static char text[21];
    int n = 0;
    uint8_t byte;
    while (n < 20 && uart_read(&byte)) text[n++] = (char)byte;
    text[n] = 0;
    return text;
}

static void test_baud_115200(void)
{
    uart_init(115200);
    TEST_ASSERT_EQUAL_UINT32(138, fake_usart2.BRR);
}

static void test_baud_9600(void)
{
    uart_init(9600);
    TEST_ASSERT_EQUAL_UINT32(1666, fake_usart2.BRR);
}

static void test_init_turns_everything_on(void)
{
    fake_usart2.CR1 = 0x1000;
    uart_init(115200);
    TEST_ASSERT_EQUAL_HEX16(0x302C, fake_usart2.CR1);
}

static void test_read_empty_returns_0(void)
{
    uint8_t byte;
    TEST_ASSERT_EQUAL_INT(0, uart_read(&byte));
}

static void test_one_byte(void)
{
    receive('A');
    TEST_ASSERT_EQUAL_STRING("A", read_all());
}

static void test_keeps_order(void)
{
    receive('a');
    receive('b');
    receive('c');
    TEST_ASSERT_EQUAL_STRING("abc", read_all());
}

static void test_handler_needs_rxne(void)
{
    fake_usart2.DR = 'x';
    USART2_IRQHandler();
    TEST_ASSERT_EQUAL_STRING("", read_all());
}

static void test_wraps_around(void)
{
    char got[21] = {0};
    for (int i = 0; i < 20; i++) {
        receive((uint8_t)('a' + i));
        uint8_t byte = 0;
        uart_read(&byte);
        got[i] = (char)byte;
    }
    TEST_ASSERT_EQUAL_STRING("abcdefghijklmnopqrst", got);
}

static void test_full_buffer_drops_new_bytes(void)
{
    for (char c = '0'; c <= '9'; c++) receive((uint8_t)c);
    TEST_ASSERT_EQUAL_STRING("0123456", read_all());
}

static void test_room_again_after_read(void)
{
    for (char c = '0'; c <= '6'; c++) receive((uint8_t)c);
    uint8_t byte;
    uart_read(&byte);
    receive('X');
    TEST_ASSERT_EQUAL_STRING("123456X", read_all());
}

/* @STEP|code|register value|lit LEDs|note. Each LED is one cell of the buffer, lit when it holds a byte. */
static void step(const char *what, uint8_t value)
{
    unsigned lit = 0;
    char text[RX_SIZE + 1] = {0};
    int n = 0;
    for (unsigned i = rx_tail % RX_SIZE; i != rx_head % RX_SIZE && n < RX_SIZE; i = (i + 1) % RX_SIZE) {
        lit |= 1u << i;
        text[n++] = (char)rx_buf[i];
    }
    printf("@STEP|%s|%u|%u|head = %u, tail = %u, buffer: \"%s\"\n", what, value, lit,
           (unsigned)rx_head, (unsigned)rx_tail, text);
}

static void receive_text(const char *text)
{
    for (int i = 0; text[i]; i++) receive((uint8_t)text[i]);
}

int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_baud_115200);
    RUN_TEST(test_baud_9600);
    RUN_TEST(test_init_turns_everything_on);
    RUN_TEST(test_read_empty_returns_0);
    RUN_TEST(test_one_byte);
    RUN_TEST(test_keeps_order);
    RUN_TEST(test_handler_needs_rxne);
    RUN_TEST(test_wraps_around);
    RUN_TEST(test_full_buffer_drops_new_bytes);
    RUN_TEST(test_room_again_after_read);
    int failures = UNITY_END();

    setUp();
    uint8_t byte = 0;
    receive_text("Hi!");
    step("receive \"Hi!\"", '!');
    uart_read(&byte);
    step("uart_read -> 'H'", byte);
    receive_text("UART!");
    step("receive \"UART!\"", '!');
    receive('?');
    step("receive '?' (full, dropped)", '?');
    uart_read(&byte);
    uart_read(&byte);
    step("uart_read twice -> \"i!\"", byte);
    receive_text("?");
    step("receive '?'", '?');
    return failures ? 1 : 0;
}
