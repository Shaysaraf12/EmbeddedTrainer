#include "unity.h"
#include "student.cpp"

void setUp() {}
void tearDown() {}

static void test_simple_pairs() { TEST_ASSERT_TRUE(is_balanced("()[]{}")); }
static void test_nested() { TEST_ASSERT_TRUE(is_balanced("([]{})")); }
static void test_other_characters() { TEST_ASSERT_TRUE(is_balanced("a(b[c]d)e")); }
static void test_empty() { TEST_ASSERT_TRUE(is_balanced("")); }
static void test_wrong_kind() { TEST_ASSERT_FALSE(is_balanced("(]")); }
static void test_wrong_order() { TEST_ASSERT_FALSE(is_balanced("([)]")); }
static void test_not_closed() { TEST_ASSERT_FALSE(is_balanced("(()")); }
static void test_closed_before_opened() { TEST_ASSERT_FALSE(is_balanced(")(")); }

int main()
{
    UNITY_BEGIN();
    RUN_TEST(test_simple_pairs);
    RUN_TEST(test_nested);
    RUN_TEST(test_other_characters);
    RUN_TEST(test_empty);
    RUN_TEST(test_wrong_kind);
    RUN_TEST(test_wrong_order);
    RUN_TEST(test_not_closed);
    RUN_TEST(test_closed_before_opened);
    return UNITY_END() ? 1 : 0;
}
