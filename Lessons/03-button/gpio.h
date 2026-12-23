#ifndef GPIO_H
#define GPIO_H

#include <stdint.h>

/* A simplified STM32-style GPIO port. */
typedef struct {
    volatile uint32_t MODER; /* 2 bits per pin: 00 input, 01 output, 10 alternate, 11 analog */
    volatile uint32_t IDR;   /* 1 bit per pin: input level, read only */
    volatile uint32_t ODR;   /* 1 bit per pin: output level */
} GPIO_TypeDef;

/* On a real chip GPIOA is a fixed address. Here it points to ordinary memory. */
extern GPIO_TypeDef fake_gpioa;
#define GPIOA (&fake_gpioa)

#endif
