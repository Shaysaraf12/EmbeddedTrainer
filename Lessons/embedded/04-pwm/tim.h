#ifndef TIM_H
#define TIM_H

#include <stdint.h>

/* A simplified STM32-style timer. */
typedef struct {
    volatile uint32_t CR1;  /* control: bit 0 (CEN) starts the counter */
    volatile uint32_t CNT;  /* the counter itself */
    volatile uint32_t PSC;  /* prescaler: the counter moves once every PSC + 1 clock pulses */
    volatile uint32_t ARR;  /* auto-reload: the counter goes 0, 1, ... ARR, then back to 0 */
    volatile uint32_t CCR1; /* compare value for PWM channel 1 */
} TIM_TypeDef;

#define TIM_CR1_CEN (1u << 0)

/* On a real chip TIM2 is a fixed address. Here it points to ordinary memory. */
extern TIM_TypeDef fake_tim2;
#define TIM2 (&fake_tim2)

#endif
