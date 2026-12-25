#ifndef UART_H
#define UART_H

#include <stdint.h>

/* A simplified STM32-style UART. */
typedef struct {
    volatile uint32_t SR;  /* status: RXNE = a byte arrived, TXE = ready to send the next byte */
    volatile uint32_t DR;  /* data: read the byte that arrived, or write a byte to send */
    volatile uint32_t BRR; /* baud rate: the clock divided by the bits per second */
    volatile uint32_t CR1; /* control */
} USART_TypeDef;

#define USART_SR_RXNE    (1u << 5)
#define USART_SR_TXE     (1u << 7)
#define USART_CR1_RE     (1u << 2)  /* receiver on */
#define USART_CR1_TE     (1u << 3)  /* transmitter on */
#define USART_CR1_RXNEIE (1u << 5)  /* interrupt when a byte arrives */
#define USART_CR1_UE     (1u << 13) /* the whole UART on */

/* On a real chip USART2 is a fixed address. Here it points to ordinary memory. */
extern USART_TypeDef fake_usart2;
#define USART2 (&fake_usart2)

#endif
