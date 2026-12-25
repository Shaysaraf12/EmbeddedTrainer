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

/* Builds a list of n nodes, and points the last one back to node `to`, or to nothing if to is -1 */
static Node* loop(int n, int to)
{
    for (int i = 0; i < n; i++) { nodes[i].value = i; nodes[i].next = i + 1 < n ? &nodes[i + 1] : nullptr; }
    if (to >= 0) nodes[n - 1].next = &nodes[to];
    return &nodes[0];
}

static void test_no_cycle() { TEST_ASSERT_FALSE(has_cycle(loop(4, -1))); }
static void test_empty() { TEST_ASSERT_FALSE(has_cycle(nullptr)); }
static void test_one_node() { TEST_ASSERT_FALSE(has_cycle(loop(1, -1))); }
static void test_points_to_itself() { TEST_ASSERT_TRUE(has_cycle(loop(1, 0))); }
static void test_back_to_head() { TEST_ASSERT_TRUE(has_cycle(loop(5, 0))); }
static void test_back_to_middle() { TEST_ASSERT_TRUE(has_cycle(loop(6, 3))); }
static void test_long_list() { TEST_ASSERT_FALSE(has_cycle(loop(1999, -1))); }
static void test_long_cycle() { TEST_ASSERT_TRUE(has_cycle(loop(1999, 1000))); }

int main()
{
    UNITY_BEGIN();
    RUN_TEST(test_no_cycle);
    RUN_TEST(test_empty);
    RUN_TEST(test_one_node);
    RUN_TEST(test_points_to_itself);
    RUN_TEST(test_back_to_head);
    RUN_TEST(test_back_to_middle);
    RUN_TEST(test_long_list);
    RUN_TEST(test_long_cycle);
    return UNITY_END() ? 1 : 0;
}
