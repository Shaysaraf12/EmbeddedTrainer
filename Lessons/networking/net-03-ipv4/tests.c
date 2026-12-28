#include <stdint.h>
#include <string.h>
#include "unity.h"

uint16_t ip_checksum(const uint8_t *data, int len);
int ipv4_header_len(const uint8_t *hdr);
int ipv4_valid(const uint8_t *hdr, int len);
uint32_t ipv4_src(const uint8_t *hdr);

/* A real UDP packet's header, 192.168.0.1 -> 192.168.0.199, checksum 0xB861 */
static const uint8_t good[20] = {0x45, 0x00, 0x00, 0x73, 0x00, 0x00, 0x40, 0x00, 0x40, 0x11,
                                 0xb8, 0x61, 0xc0, 0xa8, 0x00, 0x01, 0xc0, 0xa8, 0x00, 0xc7};
static uint8_t h[24];

void setUp(void) { memcpy(h, good, 20); }
void tearDown(void) {}

static void test_checksum_of_header(void)
{
    h[10] = h[11] = 0; /* the checksum field counts as 0 while computing */
    TEST_ASSERT_EQUAL_HEX16(0xB861, ip_checksum(h, 20));
}

static void test_checksum_with_carries(void)
{
    static const uint8_t data[] = {0xff, 0xff, 0xff, 0xff, 0x00, 0x01};
    TEST_ASSERT_EQUAL_HEX16(0xFFFE, ip_checksum(data, 6));
}

static void test_checksum_over_good_header_is_0(void) { TEST_ASSERT_EQUAL_HEX16(0x0000, ip_checksum(good, 20)); }
static void test_header_len_20(void) { TEST_ASSERT_EQUAL_INT(20, ipv4_header_len(good)); }

static void test_header_len_with_options(void)
{
    h[0] = 0x46;
    TEST_ASSERT_EQUAL_INT(24, ipv4_header_len(h));
}

static void test_valid(void) { TEST_ASSERT_EQUAL_INT(1, ipv4_valid(good, 115)); }

static void test_corrupted_byte(void)
{
    h[8] = 0x3f; /* TTL changed without fixing the checksum */
    TEST_ASSERT_EQUAL_INT(0, ipv4_valid(h, 115));
}

static void test_wrong_version(void)
{
    h[0] = 0x65;
    TEST_ASSERT_EQUAL_INT(0, ipv4_valid(h, 115));
}

static void test_ihl_too_small(void)
{
    h[0] = 0x44;
    TEST_ASSERT_EQUAL_INT(0, ipv4_valid(h, 115));
}

static void test_header_longer_than_packet(void) { TEST_ASSERT_EQUAL_INT(0, ipv4_valid(good, 16)); }
static void test_source_address(void) { TEST_ASSERT_EQUAL_HEX32(0xC0A80001, ipv4_src(good)); }

int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_checksum_of_header);
    RUN_TEST(test_checksum_with_carries);
    RUN_TEST(test_checksum_over_good_header_is_0);
    RUN_TEST(test_header_len_20);
    RUN_TEST(test_header_len_with_options);
    RUN_TEST(test_valid);
    RUN_TEST(test_corrupted_byte);
    RUN_TEST(test_wrong_version);
    RUN_TEST(test_ihl_too_small);
    RUN_TEST(test_header_longer_than_packet);
    RUN_TEST(test_source_address);
    return UNITY_END() ? 1 : 0;
}
