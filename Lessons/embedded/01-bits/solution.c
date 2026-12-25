#include <stdint.h>

// Turn bit n on
void set_bit(uint8_t *reg, uint8_t n)
{
    *reg |= (1 << n);
}

// Turn bit n off
void clear_bit(uint8_t *reg, uint8_t n)
{
    *reg &= ~(1 << n);
}

// Flip bit n
void toggle_bit(uint8_t *reg, uint8_t n)
{
    *reg ^= (1 << n);
}

// Return the value of bit n: 0 or 1
uint8_t read_bit(const uint8_t *reg, uint8_t n)
{
    return (*reg >> n) & 1;
}
