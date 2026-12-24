#include "uart.h"

#define CLOCK_HZ 16000000u // the UART's input clock: 16 MHz
#define RX_SIZE 8

// The ring buffer. Not static, so the tests and the board can look at it.
uint8_t rx_buf[RX_SIZE];
volatile uint8_t rx_head = 0; // where the next byte goes. Only the interrupt changes it
volatile uint8_t rx_tail = 0; // where the next byte is read from. Only the main loop changes it

// Set the baud rate, then turn on the UART, its receiver, its transmitter
// and the interrupt for arriving bytes
void uart_init(uint32_t baud)
{
    // TODO
}

// Put one byte in the buffer. Return 1, or 0 if the buffer is full.
int rx_put(uint8_t byte)
{
    // TODO
    return 0;
}

// Runs by itself when a byte arrives
void USART2_IRQHandler(void)
{
    // TODO
}

// Take the oldest byte from the buffer into *byte. Return 1, or 0 if the buffer is empty.
int uart_read(uint8_t *byte)
{
    // TODO
    return 0;
}
