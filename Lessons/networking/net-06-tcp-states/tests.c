#include "tcp_state.h"
#include "unity.h"

tcp_state_t tcp_next(tcp_state_t s, tcp_event_t e);

static const char *names[] = {"CLOSED", "LISTEN", "SYN_SENT", "SYN_RCVD", "ESTABLISHED",
                              "FIN_WAIT_1", "FIN_WAIT_2", "CLOSING", "TIME_WAIT", "CLOSE_WAIT", "LAST_ACK"};

static const char *name(tcp_state_t s) { return (unsigned)s < 11 ? names[s] : "?"; }

/* Runs a list of events from a state and returns the name of the state it ends in */
static const char *run(tcp_state_t s, const tcp_event_t *events, int n)
{
    for (int i = 0; i < n; i++) s = tcp_next(s, events[i]);
    return name(s);
}
#define RUN(start, ...) run(start, (tcp_event_t[]){__VA_ARGS__}, sizeof((tcp_event_t[]){__VA_ARGS__}) / sizeof(tcp_event_t))

void setUp(void) {}
void tearDown(void) {}

static void test_client_handshake(void) { TEST_ASSERT_EQUAL_STRING("ESTABLISHED", RUN(CLOSED, EV_ACTIVE_OPEN, EV_RCV_SYN_ACK)); }
static void test_server_handshake(void) { TEST_ASSERT_EQUAL_STRING("ESTABLISHED", RUN(CLOSED, EV_PASSIVE_OPEN, EV_RCV_SYN, EV_RCV_ACK)); }
static void test_client_waits_for_syn_ack(void) { TEST_ASSERT_EQUAL_STRING("SYN_SENT", RUN(CLOSED, EV_ACTIVE_OPEN)); }
static void test_active_close(void) { TEST_ASSERT_EQUAL_STRING("TIME_WAIT", RUN(ESTABLISHED, EV_CLOSE, EV_RCV_ACK, EV_RCV_FIN)); }
static void test_time_wait_ends(void) { TEST_ASSERT_EQUAL_STRING("CLOSED", RUN(TIME_WAIT, EV_TIMEOUT)); }
static void test_passive_close(void) { TEST_ASSERT_EQUAL_STRING("CLOSED", RUN(ESTABLISHED, EV_RCV_FIN, EV_CLOSE, EV_RCV_ACK)); }
static void test_close_wait_waits_for_app(void) { TEST_ASSERT_EQUAL_STRING("CLOSE_WAIT", RUN(ESTABLISHED, EV_RCV_FIN, EV_RCV_ACK)); }
static void test_simultaneous_close(void) { TEST_ASSERT_EQUAL_STRING("TIME_WAIT", RUN(ESTABLISHED, EV_CLOSE, EV_RCV_FIN, EV_RCV_ACK)); }
static void test_rst_closes_established(void) { TEST_ASSERT_EQUAL_STRING("CLOSED", RUN(ESTABLISHED, EV_RCV_RST)); }
static void test_rst_during_handshake(void) { TEST_ASSERT_EQUAL_STRING("CLOSED", RUN(SYN_SENT, EV_RCV_RST)); }
static void test_listen_ignores_rst(void) { TEST_ASSERT_EQUAL_STRING("LISTEN", RUN(LISTEN, EV_RCV_RST)); }
static void test_unexpected_event_changes_nothing(void)
{
    TEST_ASSERT_EQUAL_STRING("ESTABLISHED", RUN(ESTABLISHED, EV_RCV_SYN_ACK));
    TEST_ASSERT_EQUAL_STRING("CLOSED", RUN(CLOSED, EV_RCV_ACK));
}

int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_client_handshake);
    RUN_TEST(test_server_handshake);
    RUN_TEST(test_client_waits_for_syn_ack);
    RUN_TEST(test_active_close);
    RUN_TEST(test_time_wait_ends);
    RUN_TEST(test_passive_close);
    RUN_TEST(test_close_wait_waits_for_app);
    RUN_TEST(test_simultaneous_close);
    RUN_TEST(test_rst_closes_established);
    RUN_TEST(test_rst_during_handshake);
    RUN_TEST(test_listen_ignores_rst);
    RUN_TEST(test_unexpected_event_changes_nothing);
    return UNITY_END() ? 1 : 0;
}
