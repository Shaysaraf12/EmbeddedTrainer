#ifndef TCP_STATE_H
#define TCP_STATE_H

typedef enum {
    CLOSED, LISTEN, SYN_SENT, SYN_RCVD, ESTABLISHED,
    FIN_WAIT_1, FIN_WAIT_2, CLOSING, TIME_WAIT, CLOSE_WAIT, LAST_ACK
} tcp_state_t;

typedef enum {
    EV_PASSIVE_OPEN, /* the application listens (server) */
    EV_ACTIVE_OPEN,  /* the application connects: we send SYN (client) */
    EV_CLOSE,        /* the application closes: we send FIN */
    EV_RCV_SYN,      /* a SYN arrived */
    EV_RCV_SYN_ACK,  /* a SYN+ACK arrived */
    EV_RCV_ACK,      /* an ACK for what we sent arrived */
    EV_RCV_FIN,      /* a FIN arrived */
    EV_RCV_RST,      /* a RST arrived */
    EV_TIMEOUT       /* the TIME_WAIT timer ran out */
} tcp_event_t;

#endif
