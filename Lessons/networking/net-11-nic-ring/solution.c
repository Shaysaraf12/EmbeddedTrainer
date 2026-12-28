#include "nic.h"

static uint32_t head = 0; // the next descriptor to check

// Give every descriptor to the NIC, start from descriptor 0, and ring the doorbell
void rx_init(void)
{
    for (int i = 0; i < RING_SIZE; i++)
        rx_ring[i].status = DESC_OWN;
    head = 0;
    RX_TAIL = RING_SIZE - 1;
}

// Collect up to budget packets that the NIC finished. Return how many were collected.
int rx_poll(int budget)
{
    int done = 0;
    while (done < budget && !(rx_ring[head].status & DESC_OWN)) {
        deliver(rx_ring[head].buf, rx_ring[head].length);
        rx_ring[head].status = DESC_OWN;
        RX_TAIL = head;
        head = (head + 1) % RING_SIZE;
        done++;
    }
    return done;
}
