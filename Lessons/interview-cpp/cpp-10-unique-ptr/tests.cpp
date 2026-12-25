#include <utility>
#include "unity.h"
#include "student.cpp"

/* Counts how many objects exist and how many were deleted */
struct Tracked {
    static int alive, deleted;
    int value;
    explicit Tracked(int v) : value(v) { alive++; }
    ~Tracked() { alive--; deleted++; }
};
int Tracked::alive = 0, Tracked::deleted = 0;

void setUp() { Tracked::alive = Tracked::deleted = 0; }
void tearDown() {}

static void test_destructor_deletes()
{
    { UniquePtr<Tracked> p(new Tracked(5)); }
    TEST_ASSERT_EQUAL_INT(0, Tracked::alive);
}

static void test_empty_is_fine()
{
    { UniquePtr<Tracked> p; }
    TEST_ASSERT_EQUAL_INT(0, Tracked::deleted);
}

static void test_move_constructor_takes_ownership()
{
    UniquePtr<Tracked> a(new Tracked(1));
    UniquePtr<Tracked> b(std::move(a));
    TEST_ASSERT_NULL(a.get());
    TEST_ASSERT_NOT_NULL(b.get());
    TEST_ASSERT_EQUAL_INT(1, (*b).value);
}

static void test_move_constructor_deletes_once()
{
    {
        UniquePtr<Tracked> a(new Tracked(1));
        UniquePtr<Tracked> b(std::move(a));
    }
    TEST_ASSERT_EQUAL_INT(1, Tracked::deleted);
}

static void test_move_assignment_frees_the_old_object()
{
    UniquePtr<Tracked> a(new Tracked(1));
    UniquePtr<Tracked> b(new Tracked(2));
    b = std::move(a);
    TEST_ASSERT_EQUAL_INT(1, Tracked::alive);
    TEST_ASSERT_NULL(a.get());
    TEST_ASSERT_NOT_NULL(b.get());
    TEST_ASSERT_EQUAL_INT(1, (*b).value);
}

static void test_self_move_keeps_the_object()
{
    UniquePtr<Tracked> a(new Tracked(1));
    UniquePtr<Tracked>& same = a;
    a = std::move(same);
    TEST_ASSERT_NOT_NULL(a.get());
    TEST_ASSERT_EQUAL_INT(1, Tracked::alive);
}

int main()
{
    UNITY_BEGIN();
    RUN_TEST(test_destructor_deletes);
    RUN_TEST(test_empty_is_fine);
    RUN_TEST(test_move_constructor_takes_ownership);
    RUN_TEST(test_move_constructor_deletes_once);
    RUN_TEST(test_move_assignment_frees_the_old_object);
    RUN_TEST(test_self_move_keeps_the_object);
    return UNITY_END() ? 1 : 0;
}
