#include <stdint.h>
#include "unity.h"

int eth_is_broadcast(const uint8_t *frame);
uint16_t eth_type(const uint8_t *frame);
int eth_payload_offset(const uint8_t *frame);
int eth_vlan_id(const uint8_t *frame);

/* An IPv4 frame to a normal MAC, and the same with a VLAN tag (id 100, priority 5) */
static const uint8_t ipv4[] = {0x00, 0x1b, 0x21, 0x3c, 0x4d, 0x5e, 0x00, 0x1b, 0x21, 0x01, 0x02, 0x03, 0x08, 0x00, 0x45};
static const uint8_t arp_bcast[] = {0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x00, 0x1b, 0x21, 0x01, 0x02, 0x03, 0x08, 0x06, 0x00};
static const uint8_t almost_bcast[] = {0xff, 0xff, 0xff, 0xff, 0xff, 0xfe, 0x00, 0x1b, 0x21, 0x01, 0x02, 0x03, 0x08, 0x06, 0x00};
static const uint8_t ipv6[] = {0x00, 0x1b, 0x21, 0x3c, 0x4d, 0x5e, 0x00, 0x1b, 0x21, 0x01, 0x02, 0x03, 0x86, 0xdd, 0x60};
static const uint8_t vlan[] = {0x00, 0x1b, 0x21, 0x3c, 0x4d, 0x5e, 0x00, 0x1b, 0x21, 0x01, 0x02, 0x03,
                               0x81, 0x00, 0xa0, 0x64, 0x08, 0x00, 0x45};

void setUp(void) {}
void tearDown(void) {}

static void test_broadcast(void) { TEST_ASSERT_EQUAL_INT(1, eth_is_broadcast(arp_bcast)); }
static void test_not_broadcast(void) { TEST_ASSERT_EQUAL_INT(0, eth_is_broadcast(ipv4)); }
static void test_one_byte_short_of_broadcast(void) { TEST_ASSERT_EQUAL_INT(0, eth_is_broadcast(almost_bcast)); }
static void test_type_ipv4(void) { TEST_ASSERT_EQUAL_HEX16(0x0800, eth_type(ipv4)); }
static void test_type_arp(void) { TEST_ASSERT_EQUAL_HEX16(0x0806, eth_type(arp_bcast)); }
static void test_type_ipv6(void) { TEST_ASSERT_EQUAL_HEX16(0x86DD, eth_type(ipv6)); }
static void test_type_after_vlan_tag(void) { TEST_ASSERT_EQUAL_HEX16(0x0800, eth_type(vlan)); }
static void test_offset_plain(void) { TEST_ASSERT_EQUAL_INT(14, eth_payload_offset(ipv4)); }
static void test_offset_vlan(void) { TEST_ASSERT_EQUAL_INT(18, eth_payload_offset(vlan)); }
static void test_vlan_id(void) { TEST_ASSERT_EQUAL_INT(100, eth_vlan_id(vlan)); }
static void test_no_vlan(void) { TEST_ASSERT_EQUAL_INT(-1, eth_vlan_id(ipv4)); }

int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_broadcast);
    RUN_TEST(test_not_broadcast);
    RUN_TEST(test_one_byte_short_of_broadcast);
    RUN_TEST(test_type_ipv4);
    RUN_TEST(test_type_arp);
    RUN_TEST(test_type_ipv6);
    RUN_TEST(test_type_after_vlan_tag);
    RUN_TEST(test_offset_plain);
    RUN_TEST(test_offset_vlan);
    RUN_TEST(test_vlan_id);
    RUN_TEST(test_no_vlan);
    return UNITY_END() ? 1 : 0;
}
