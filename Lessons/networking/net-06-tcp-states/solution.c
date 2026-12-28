#include "tcp_state.h"

// The next state of a connection in state s when event e happens.
// An event that does not fit the state changes nothing.
tcp_state_t tcp_next(tcp_state_t s, tcp_event_t e)
{
    if (e == EV_RCV_RST)
        return s == LISTEN ? LISTEN : CLOSED;

    switch (s) {
    case CLOSED:
        if (e == EV_PASSIVE_OPEN) return LISTEN;
        if (e == EV_ACTIVE_OPEN) return SYN_SENT;
        break;
    case LISTEN:
        if (e == EV_RCV_SYN) return SYN_RCVD;
        if (e == EV_CLOSE) return CLOSED;
        break;
    case SYN_SENT:
        if (e == EV_RCV_SYN_ACK) return ESTABLISHED;
        if (e == EV_CLOSE) return CLOSED;
        break;
    case SYN_RCVD:
        if (e == EV_RCV_ACK) return ESTABLISHED;
        break;
    case ESTABLISHED:
        if (e == EV_CLOSE) return FIN_WAIT_1;
        if (e == EV_RCV_FIN) return CLOSE_WAIT;
        break;
    case FIN_WAIT_1:
        if (e == EV_RCV_ACK) return FIN_WAIT_2;
        if (e == EV_RCV_FIN) return CLOSING;
        break;
    case FIN_WAIT_2:
        if (e == EV_RCV_FIN) return TIME_WAIT;
        break;
    case CLOSING:
        if (e == EV_RCV_ACK) return TIME_WAIT;
        break;
    case TIME_WAIT:
        if (e == EV_TIMEOUT) return CLOSED;
        break;
    case CLOSE_WAIT:
        if (e == EV_CLOSE) return LAST_ACK;
        break;
    case LAST_ACK:
        if (e == EV_RCV_ACK) return CLOSED;
        break;
    }
    return s;
}
