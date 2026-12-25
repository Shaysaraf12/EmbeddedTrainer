#include <string>
#include "unity.h"
#include "student.cpp"

void setUp() {}
void tearDown() {}

static void test_greeting()
{
    std::string s = make_greeting("Dana");
    TEST_ASSERT_EQUAL_STRING("Hello, Dana!", s.c_str());
}

static void test_two_greetings()
{
    std::string a = make_greeting("Dana");
    std::string b = make_greeting("Yoni");
    TEST_ASSERT_EQUAL_STRING("Hello, Dana!", a.c_str());
    TEST_ASSERT_EQUAL_STRING("Hello, Yoni!", b.c_str());
}

int main()
{
    UNITY_BEGIN();
    RUN_TEST(test_greeting);
    RUN_TEST(test_two_greetings);
    return UNITY_END() ? 1 : 0;
}
