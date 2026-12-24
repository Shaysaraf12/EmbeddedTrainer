#ifndef I2C_H
#define I2C_H

#include <stdint.h>

/* Ready-made I2C steps. On a real chip each one sets a bit in the I2C registers
   and waits for the hardware to finish. */
void i2c_start(void);           /* START: take the bus and begin a conversation */
void i2c_stop(void);            /* STOP: end the conversation and free the bus */
int i2c_write(uint8_t byte);    /* send one byte. Returns 1 if the device answered ACK */
uint8_t i2c_read(int ack);      /* receive one byte. ack = 1 asks for more, 0 (NACK) says it was the last */

#endif
