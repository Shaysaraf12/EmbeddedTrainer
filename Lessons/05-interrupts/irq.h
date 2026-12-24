#ifndef IRQ_H
#define IRQ_H

#include <stdint.h>

/* Simplified STM32 EXTI: turns a change on a pin into an interrupt request. */
typedef struct {
    volatile uint32_t IMR;  /* interrupt mask: 1 lets line n ask for an interrupt */
    volatile uint32_t RTSR; /* rising trigger: 1 fires line n when its pin goes from 0 to 1 */
    volatile uint32_t PR;   /* pending: 1 means line n fired. Write 1 to clear it */
} EXTI_TypeDef;

/* Simplified NVIC: the interrupt controller inside the Cortex-M core. */
typedef struct {
    volatile uint32_t ISER; /* set-enable: 1 lets interrupt number n reach the CPU */
} NVIC_Type;

#define EXTI0_IRQn 6 /* the interrupt number of EXTI line 0 */

/* On a real chip these are fixed addresses. Here they point to ordinary memory. */
extern EXTI_TypeDef fake_exti;
extern NVIC_Type fake_nvic;
#define EXTI (&fake_exti)
#define NVIC (&fake_nvic)

/* Turn all interrupts off, and on again. On a real Cortex-M each is one instruction. */
void __disable_irq(void);
void __enable_irq(void);

#endif
