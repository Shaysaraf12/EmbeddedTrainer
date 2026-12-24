#include "i2c.h"

#define SENSOR_ADDR 0x48 // the temperature sensor's 7-bit address
#define TEMP_REG 0x00    // the sensor register that holds the temperature

// Read len bytes from the device at addr, starting at register reg.
// Return 0, or -1 if the device did not answer.
int i2c_read_regs(uint8_t addr, uint8_t reg, uint8_t *buf, int len)
{
    i2c_start();
    if (!i2c_write((uint8_t)(addr << 1))) {
        i2c_stop();
        return -1;
    }
    i2c_write(reg);
    i2c_start();
    i2c_write((uint8_t)((addr << 1) | 1));
    for (int i = 0; i < len; i++)
        buf[i] = i2c_read(i < len - 1);
    i2c_stop();
    return 0;
}

// Read the temperature register (2 bytes) and return the temperature in 1/16 degree units
int16_t temp_raw(void)
{
    uint8_t buf[2] = {0};
    i2c_read_regs(SENSOR_ADDR, TEMP_REG, buf, 2);
    return (int16_t)((buf[0] << 8) | buf[1]) >> 4;
}

// Turn 1/16 degree units into hundredths of a degree: 400 -> 2500, which means 25.00
int temp_centi(int16_t raw)
{
    return raw * 100 / 16;
}
