#include "gpio.h"

#define BUTTON_PIN 0
#define STABLE_TICKS 5

// static: these keep their values between calls
static uint8_t stable_state = 0; // confirmed state: 0 released, 1 pressed
static uint8_t count = 0;        // readings in a row that differ from stable_state

// Make the button pin an input (MODER = 00) and reset the state
void button_init(void)
{
    GPIOA->MODER &= ~(3u << (BUTTON_PIN * 2));
    stable_state = 0;
    count = 0;
}

// Return 1 if the button is pressed right now, otherwise 0
int button_read(void)
{
    return (GPIOA->IDR >> BUTTON_PIN) & 1u;
}

// Called once every millisecond.
// Return 1 only once per press, after it has been stable for STABLE_TICKS readings.
int button_update(void)
{
    int raw = button_read();
    if (raw == stable_state) {
        count = 0;
        return 0;
    }
    count++;
    if (count < STABLE_TICKS)
        return 0;
    stable_state = raw;
    count = 0;
    return stable_state == 1;
}
