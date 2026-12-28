#ifndef NIC_H
#define NIC_H

#include <stdint.h>

#define RING_SIZE 8
#define DESC_OWN (1u << 0) /* 1: the NIC owns the descriptor and may write a packet into it. 0: the driver owns it */

/* One RX descriptor: where the NIC should put a packet, and what it reports back */
typedef struct {
    volatile uint32_t status; /* DESC_OWN, and other bits the NIC may set */
    volatile uint32_t length; /* the NIC writes the packet length here */
    uint8_t *buf;             /* the packet buffer, 2048 bytes */
} rx_desc_t;

extern rx_desc_t rx_ring[RING_SIZE];

/* Doorbell register: the driver writes here the index of the last descriptor it gave back to the NIC */
extern volatile uint32_t RX_TAIL;

/* Ready for you: hands one packet to the network stack */
void deliver(const uint8_t *data, uint32_t length);

#endif
