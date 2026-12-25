#include <string>
#include <initializer_list>
#include "unity.h"
#include "student.cpp"

static Node nodes[2000];

/* Builds a list from the values and returns its head */
[[maybe_unused]] static Node* build(std::initializer_list<int> values)
{
    int n = 0;
    for (int v : values) { nodes[n].value = v; nodes[n].next = nullptr; n++; }
    for (int i = 0; i + 1 < n; i++) nodes[i].next = &nodes[i + 1];
    return n ? &nodes[0] : nullptr;
}

/* The values of a list as text, at most 20 of them, so a broken list can't loop forever */
[[maybe_unused]] static std::string text(const Node* head)
{
    std::string out;
    for (int i = 0; head && i < 20; i++, head = head->next) {
        if (!out.empty()) out += " ";
        out += std::to_string(head->value);
    }
    return out;
}

void setUp() {}
void tearDown() {}

static void test_reverse_three() { TEST_ASSERT_EQUAL_STRING("3 2 1", text(reverse(build({1, 2, 3}))).c_str()); }
static void test_reverse_five() { TEST_ASSERT_EQUAL_STRING("9 7 5 3 1", text(reverse(build({1, 3, 5, 7, 9}))).c_str()); }
static void test_reverse_one() { TEST_ASSERT_EQUAL_STRING("7", text(reverse(build({7}))).c_str()); }
static void test_reverse_empty() { TEST_ASSERT_NULL(reverse(nullptr)); }

static void test_old_head_is_last()
{
    Node* head = build({1, 2, 3});
    reverse(head);
    TEST_ASSERT_NULL(head->next);
}

int main()
{
    UNITY_BEGIN();
    RUN_TEST(test_reverse_three);
    RUN_TEST(test_reverse_five);
    RUN_TEST(test_reverse_one);
    RUN_TEST(test_reverse_empty);
    RUN_TEST(test_old_head_is_last);
    return UNITY_END() ? 1 : 0;
}
