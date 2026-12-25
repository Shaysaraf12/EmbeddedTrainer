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

static void test_three() { TEST_ASSERT_EQUAL_STRING("3 2 1", text(reversed({1, 2, 3})).c_str()); }
static void test_one() { TEST_ASSERT_EQUAL_STRING("7", text(reversed({7})).c_str()); }
static void test_empty() { TEST_ASSERT_EQUAL_STRING("", text(reversed({})).c_str()); }

int main()
{
    UNITY_BEGIN();
    RUN_TEST(test_three);
    RUN_TEST(test_one);
    RUN_TEST(test_empty);
    return UNITY_END() ? 1 : 0;
}
