#include "unity.h"
#include "student.cpp"

void setUp() { live_images = 0; }
void tearDown() {}

static void test_destroy_runs_image_destructor()
{
    destroy(make_image());
    TEST_ASSERT_EQUAL_INT(0, live_images);
}

static void test_three_images()
{
    Shape* a = make_image();
    Shape* b = make_image();
    Shape* c = make_image();
    destroy(a);
    destroy(b);
    destroy(c);
    TEST_ASSERT_EQUAL_INT(0, live_images);
}

static void test_area_still_works()
{
    Shape* s = make_image();
    TEST_ASSERT_EQUAL_INT(1000, (int)s->area());
    destroy(s);
}

int main()
{
    UNITY_BEGIN();
    RUN_TEST(test_destroy_runs_image_destructor);
    RUN_TEST(test_three_images);
    RUN_TEST(test_area_still_works);
    return UNITY_END() ? 1 : 0;
}
