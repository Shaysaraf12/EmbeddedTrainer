#include "unity.h"
#include "student.cpp"

void setUp() {}
void tearDown() {}

static void test_small() { TEST_ASSERT_EQUAL_INT(5, midpoint(0, 10)); }
static void test_rounds_down() { TEST_ASSERT_EQUAL_INT(3, midpoint(3, 4)); }
static void test_same() { TEST_ASSERT_EQUAL_INT(7, midpoint(7, 7)); }
static void test_large() { TEST_ASSERT_EQUAL_INT(2050000000, midpoint(2000000000, 2100000000)); }
static void test_near_max() { TEST_ASSERT_EQUAL_INT(2147483643, midpoint(2147483640, 2147483646)); }

int main()
{
    UNITY_BEGIN();
    RUN_TEST(test_small);
    RUN_TEST(test_rounds_down);
    RUN_TEST(test_same);
    RUN_TEST(test_large);
    RUN_TEST(test_near_max);
    return UNITY_END() ? 1 : 0;
}
