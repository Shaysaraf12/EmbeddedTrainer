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
    USART2->BRR = CLOCK_HZ / baud;
    USART2->CR1 |= USART_CR1_UE | USART_CR1_TE | USART_CR1_RE | USART_CR1_RXNEIE;
}

// Put one byte in the buffer. Return 1, or 0 if the buffer is full.
int rx_put(uint8_t byte)
{
    uint8_t next = (rx_head + 1) % RX_SIZE;
    if (next == rx_tail)
        return 0;
    rx_buf[rx_head] = byte;
    rx_head = next;
    return 1;
}

// Runs by itself when a byte arrives
void USART2_IRQHandler(void)
{
    if (USART2->SR & USART_SR_RXNE)
        rx_put((uint8_t)USART2->DR);
}

// Take the oldest byte from the buffer into *byte. Return 1, or 0 if the buffer is empty.
int uart_read(uint8_t *byte)
{
    if (rx_tail == rx_head)
        return 0;
    *byte = rx_buf[rx_tail];
    rx_tail = (rx_tail + 1) % RX_SIZE;
    return 1;
}
