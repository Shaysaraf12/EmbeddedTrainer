#include "tim.h"

#define CLOCK_HZ 16000000u // the timer's input clock: 16 MHz

// Make the counter move tick_hz times a second and restart every `period` ticks.
// Then start the timer.
void timer_init(uint32_t tick_hz, uint32_t period)
{
    // TODO
}

// Set how much of each period the output is high, in percent (0 to 100).
void pwm_set_duty(uint32_t percent)
{
    // TODO
}

// What the hardware checks on every tick: the output is 1 while the counter is below CCR1.
int pwm_level(void)
{
    // TODO
    return 0;
}
