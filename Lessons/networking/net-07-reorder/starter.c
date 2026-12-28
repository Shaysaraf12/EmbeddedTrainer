#include <stdint.h>

#define MAX_SAVED 8

// Segments that arrived early: where they start and how long they are
static uint32_t saved_seq[MAX_SAVED];
static uint32_t saved_len[MAX_SAVED];
static int saved_count = 0;

static uint32_t rcv_nxt; // the next byte we expect

// 1 if sequence number a comes before b, even across the wrap from 0xFFFFFFFF to 0
int seq_lt(uint32_t a, uint32_t b)
{
    // TODO
    return 0;
}

// A new connection: the first byte will be isn
void rx_init(uint32_t isn)
{
    // TODO
}

// A segment arrived. Return the ACK: the next byte we expect.
uint32_t rx_segment(uint32_t seq, uint32_t len)
{
    // TODO
    return 0;
}
