#include "irq.h"

#define BUTTON_LINE 0 // the button is on PA0, so it uses EXTI line 0

// volatile: changed by the interrupt, read by the main loop
static volatile uint32_t presses = 0;

// Let a rising edge on PA0 raise interrupt EXTI0
void button_irq_init(void)
{
    EXTI->RTSR |= (1u << BUTTON_LINE);
    EXTI->IMR |= (1u << BUTTON_LINE);
    NVIC->ISER |= (1u << EXTI0_IRQn);
}

// Runs by itself whenever EXTI0 fires
void EXTI0_IRQHandler(void)
{
    if (EXTI->PR & (1u << BUTTON_LINE)) {
        EXTI->PR = (1u << BUTTON_LINE);
        presses++;
    }
}

// Called by the main loop: return how many presses happened since the last call,
// and start counting again from 0
uint32_t take_presses(void)
{
    __disable_irq();
    uint32_t count = presses;
    presses = 0;
    __enable_irq();
    return count;
}
