#include <stdint.h>
#include "unity.h"

int seq_lt(uint32_t a, uint32_t b);
void rx_init(uint32_t isn);
uint32_t rx_segment(uint32_t seq, uint32_t len);

void setUp(void) { rx_init(1000); }
void tearDown(void) {}

static void test_seq_lt_simple(void)
{
    TEST_ASSERT_EQUAL_INT(1, seq_lt(5, 10));
    TEST_ASSERT_EQUAL_INT(0, seq_lt(10, 5));
    TEST_ASSERT_EQUAL_INT(0, seq_lt(7, 7));
}

static void test_seq_lt_across_wrap(void)
{
    TEST_ASSERT_EQUAL_INT(1, seq_lt(0xFFFFFFF0u, 10));
    TEST_ASSERT_EQUAL_INT(0, seq_lt(10, 0xFFFFFFF0u));
}

static void test_in_order(void)
{
    TEST_ASSERT_EQUAL_UINT32(1100, rx_segment(1000, 100));
    TEST_ASSERT_EQUAL_UINT32(1200, rx_segment(1100, 100));
}

static void test_gap_keeps_ack(void)
{
    TEST_ASSERT_EQUAL_UINT32(1000, rx_segment(1100, 100));
}

static void test_reordered_pair(void)
{
    rx_segment(1100, 100);
    TEST_ASSERT_EQUAL_UINT32(1200, rx_segment(1000, 100));
}

static void test_fills_several_saved(void)
{
    rx_segment(1300, 100);
    rx_segment(1100, 100);
    rx_segment(1200, 100);
    TEST_ASSERT_EQUAL_UINT32(1400, rx_segment(1000, 100));
}

static void test_still_a_gap(void)
{
    rx_segment(1200, 100);
    TEST_ASSERT_EQUAL_UINT32(1100, rx_segment(1000, 100));
}

static void test_duplicate_ignored(void)
{
    rx_segment(1000, 100);
    TEST_ASSERT_EQUAL_UINT32(1100, rx_segment(1000, 100));
}

static void test_overlap_takes_new_part(void)
{
    rx_segment(1000, 100);
    TEST_ASSERT_EQUAL_UINT32(1250, rx_segment(1050, 200));
}

static void test_old_saved_segment_is_dropped(void)
{
    rx_segment(1100, 50);      /* saved: 1100-1149 */
    rx_segment(1000, 300);     /* covers it all: rcv_nxt = 1300 */
    TEST_ASSERT_EQUAL_UINT32(1400, rx_segment(1300, 100));
}

static void test_across_wrap(void)
{
    rx_init(0xFFFFFF00u);
    rx_segment(0x00000000u, 100); /* arrives early, after the wrap */
    TEST_ASSERT_EQUAL_UINT32(100, rx_segment(0xFFFFFF00u, 256));
}

int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_seq_lt_simple);
    RUN_TEST(test_seq_lt_across_wrap);
    RUN_TEST(test_in_order);
    RUN_TEST(test_gap_keeps_ack);
    RUN_TEST(test_reordered_pair);
    RUN_TEST(test_fills_several_saved);
    RUN_TEST(test_still_a_gap);
    RUN_TEST(test_duplicate_ignored);
    RUN_TEST(test_overlap_takes_new_part);
    RUN_TEST(test_old_saved_segment_is_dropped);
    RUN_TEST(test_across_wrap);
    return UNITY_END() ? 1 : 0;
}
