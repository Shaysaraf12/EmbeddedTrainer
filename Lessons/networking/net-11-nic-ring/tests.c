#include <stdio.h>
#include <string.h>
#include "nic.h"
#include "unity.h"

rx_desc_t rx_ring[RING_SIZE];
volatile uint32_t RX_TAIL;
static uint8_t buffers[RING_SIZE][2048];

void rx_init(void);
int rx_poll(int budget);

/* What the network stack received */
static char got[200];
static int delivered;
void deliver(const uint8_t *data, uint32_t length)
{
    char one[40];
    snprintf(one, sizeof one, "%s%.*s", delivered ? " " : "", (int)(length < 30 ? length : 30), (const char *)data);
    if (strlen(got) + strlen(one) < sizeof got) strcat(got, one);
    delivered++;
}

/* The pretend NIC: writes the next packet into its next descriptor, if it owns it */
static int nic_next, missed;
static void nic_receive(const char *packet)
{
    rx_desc_t *d = &rx_ring[nic_next];
    if (!(d->status & DESC_OWN)) { missed++; return; }
    memcpy(d->buf, packet, strlen(packet));
    d->length = (uint32_t)strlen(packet);
    d->status = 0; /* done: the driver owns it now */
    nic_next = (nic_next + 1) % RING_SIZE;
}

void setUp(void)
{
    memset(rx_ring, 0, sizeof rx_ring);
    for (int i = 0; i < RING_SIZE; i++) rx_ring[i].buf = buffers[i];
    RX_TAIL = 99;
    got[0] = 0;
    delivered = nic_next = missed = 0;
    rx_init();
}
void tearDown(void) {}

static void test_init_gives_all_to_nic(void)
{
    for (int i = 0; i < RING_SIZE; i++) TEST_ASSERT_EQUAL_HEX32(DESC_OWN, rx_ring[i].status);
}

static void test_init_rings_doorbell(void) { TEST_ASSERT_EQUAL_UINT32(RING_SIZE - 1, RX_TAIL); }
static void test_nothing_to_collect(void) { TEST_ASSERT_EQUAL_INT(0, rx_poll(64)); }

static void test_one_packet(void)
{
    nic_receive("hello");
    TEST_ASSERT_EQUAL_INT(1, rx_poll(64));
    TEST_ASSERT_EQUAL_STRING("hello", got);
}

static void test_keeps_order(void)
{
    nic_receive("one");
    nic_receive("two");
    nic_receive("three");
    rx_poll(64);
    TEST_ASSERT_EQUAL_STRING("one two three", got);
}

static void test_respects_budget(void)
{
    for (int i = 0; i < 5; i++) nic_receive("p");
    TEST_ASSERT_EQUAL_INT(3, rx_poll(3));
    TEST_ASSERT_EQUAL_INT(2, rx_poll(3));
}

static void test_gives_descriptor_back(void)
{
    nic_receive("x");
    rx_poll(64);
    TEST_ASSERT_EQUAL_HEX32(DESC_OWN, rx_ring[0].status);
    TEST_ASSERT_EQUAL_UINT32(0, RX_TAIL);
}

static void test_wraps_around_the_ring(void)
{
    char name[8];
    for (int round = 0; round < 4; round++) {
        for (int i = 0; i < 5; i++) { snprintf(name, sizeof name, "%c", 'a' + round * 5 + i); nic_receive(name); }
        rx_poll(64);
    }
    TEST_ASSERT_EQUAL_STRING("a b c d e f g h i j k l m n o p q r s t", got);
    TEST_ASSERT_EQUAL_INT(0, missed);
}

static void test_full_ring_drops_until_driver_catches_up(void)
{
    for (int i = 0; i < 10; i++) nic_receive("p");
    TEST_ASSERT_EQUAL_INT(2, missed);
    TEST_ASSERT_EQUAL_INT(8, rx_poll(64));
    nic_receive("again");
    TEST_ASSERT_EQUAL_INT(1, rx_poll(64));
}

int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_init_gives_all_to_nic);
    RUN_TEST(test_init_rings_doorbell);
    RUN_TEST(test_nothing_to_collect);
    RUN_TEST(test_one_packet);
    RUN_TEST(test_keeps_order);
    RUN_TEST(test_respects_budget);
    RUN_TEST(test_gives_descriptor_back);
    RUN_TEST(test_wraps_around_the_ring);
    RUN_TEST(test_full_ring_drops_until_driver_catches_up);
    return UNITY_END() ? 1 : 0;
}
