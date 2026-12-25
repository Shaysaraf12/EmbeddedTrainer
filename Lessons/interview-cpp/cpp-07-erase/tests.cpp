#include <string>
#include <vector>
#include "unity.h"
#include "student.cpp"

static std::string text(const std::vector<int>& v)
{
    std::string out;
    for (int x : v) { if (!out.empty()) out += " "; out += std::to_string(x); }
    return out;
}

void setUp() {}
void tearDown() {}

static std::string after(std::vector<int> v) { remove_evens(v); return text(v); }

static void test_one_even() { TEST_ASSERT_EQUAL_STRING("1 3", after({1, 2, 3}).c_str()); }
static void test_two_evens_in_a_row() { TEST_ASSERT_EQUAL_STRING("1 3", after({1, 2, 2, 3}).c_str()); }
static void test_evens_at_the_start() { TEST_ASSERT_EQUAL_STRING("1", after({2, 2, 1}).c_str()); }
static void test_mostly_evens() { TEST_ASSERT_EQUAL_STRING("7", after({2, 4, 6, 7}).c_str()); }
static void test_no_evens() { TEST_ASSERT_EQUAL_STRING("1 3 5", after({1, 3, 5}).c_str()); }

int main()
{
    UNITY_BEGIN();
    RUN_TEST(test_one_even);
    RUN_TEST(test_two_evens_in_a_row);
    RUN_TEST(test_evens_at_the_start);
    RUN_TEST(test_mostly_evens);
    RUN_TEST(test_no_evens);
    return UNITY_END() ? 1 : 0;
}
