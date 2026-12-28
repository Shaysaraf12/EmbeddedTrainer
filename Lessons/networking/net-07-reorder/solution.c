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
    return (int32_t)(a - b) < 0;
}

// A new connection: the first byte will be isn
void rx_init(uint32_t isn)
{
    rcv_nxt = isn;
    saved_count = 0;
}

// Takes in whatever part of [seq, seq + len) is new and starts at rcv_nxt or before it
static int take(uint32_t seq, uint32_t len)
{
    uint32_t end = seq + len;
    if (seq_lt(rcv_nxt, seq) || !seq_lt(rcv_nxt, end))
        return 0; // starts after a gap, or nothing new in it
    rcv_nxt = end;
    return 1;
}

// A segment arrived. Return the ACK: the next byte we expect.
uint32_t rx_segment(uint32_t seq, uint32_t len)
{
    if (len == 0)
        return rcv_nxt;
    if (!take(seq, len)) {
        // It arrived early: keep it for later, if there is room
        if (seq_lt(rcv_nxt, seq) && saved_count < MAX_SAVED) {
            saved_seq[saved_count] = seq;
            saved_len[saved_count] = len;
            saved_count++;
        }
        return rcv_nxt;
    }
    // The gap may be filled now: take in saved segments until nothing more fits
    for (int moved = 1; moved;) {
        moved = 0;
        for (int i = 0; i < saved_count; i++) {
            if (take(saved_seq[i], saved_len[i]) || !seq_lt(rcv_nxt, saved_seq[i] + saved_len[i])) {
                saved_seq[i] = saved_seq[saved_count - 1];
                saved_len[i] = saved_len[saved_count - 1];
                saved_count--;
                moved = 1;
                break;
            }
        }
    }
    return rcv_nxt;
}
