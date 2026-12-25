#include "i2c.h"

#define SENSOR_ADDR 0x48 // the temperature sensor's 7-bit address
#define TEMP_REG 0x00    // the sensor register that holds the temperature

// Read len bytes from the device at addr, starting at register reg.
// Return 0, or -1 if the device did not answer.
int i2c_read_regs(uint8_t addr, uint8_t reg, uint8_t *buf, int len)
{
    // TODO
    return -1;
}

// Read the temperature register (2 bytes) and return the temperature in 1/16 degree units
int16_t temp_raw(void)
{
    // TODO
    return 0;
}

// Turn 1/16 degree units into hundredths of a degree: 400 -> 2500, which means 25.00
int temp_centi(int16_t raw)
{
    // TODO
    return 0;
}
