#include "gpio.h"

#define BUTTON_PIN 0
#define STABLE_TICKS 5

// static: these keep their values between calls
static uint8_t stable_state = 0; // confirmed state: 0 released, 1 pressed
static uint8_t count = 0;        // readings in a row that differ from stable_state

// Make the button pin an input (MODER = 00) and reset the state
void button_init(void)
{
    // TODO
}

// Return 1 if the button is pressed right now, otherwise 0
int button_read(void)
{
    // TODO
    return 0;
}

// Called once every millisecond.
// Return 1 only once per press, after it has been stable for STABLE_TICKS readings.
int button_update(void)
{
    // TODO
    return 0;
}
