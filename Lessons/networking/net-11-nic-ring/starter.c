#include "nic.h"

static uint32_t head = 0; // the next descriptor to check

// Give every descriptor to the NIC, start from descriptor 0, and ring the doorbell
void rx_init(void)
{
    // TODO
}

// Collect up to budget packets that the NIC finished. Return how many were collected.
int rx_poll(int budget)
{
    // TODO
    return 0;
}
