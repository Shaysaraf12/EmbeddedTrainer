#include "irq.h"

#define BUTTON_LINE 0 // the button is on PA0, so it uses EXTI line 0

// volatile: changed by the interrupt, read by the main loop
static volatile uint32_t presses = 0;

// Let a rising edge on PA0 raise interrupt EXTI0
void button_irq_init(void)
{
    // TODO
}

// Runs by itself whenever EXTI0 fires
void EXTI0_IRQHandler(void)
{
    // TODO
}

// Called by the main loop: return how many presses happened since the last call,
// and start counting again from 0
uint32_t take_presses(void)
{
    // TODO
    return 0;
}
