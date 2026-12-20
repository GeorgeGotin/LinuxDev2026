#include <check.h>
#include "buf.h"

START_TEST(test_init)
{
    float *a = 0;
    ck_assert_uint_eq(buf_capacity(a), 0);
    ck_assert_uint_eq(buf_size(a), 0);
    buf_push(a, 1.3f);
    ck_assert_uint_eq(buf_size(a), 1);
    ck_assert(a[0] == (float) 1.3f);
    buf_clear(a);
    ck_assert_uint_eq(buf_size(a), 0);
    ck_assert(a != NULL);
    buf_free(a);
    ck_assert(a == NULL);
}
END_TEST

START_TEST(test_null)
{
    float *a = 0;
    buf_clear(a);
    ck_assert_uint_eq(buf_size(a), 0);
    ck_assert(a == NULL);
}
END_TEST

START_TEST(test_operators)
{
    long *ai = 0;
    for (int i = 0; i < 10000; i++) {
        buf_push(ai, i);
    }
    ck_assert_uint_eq(buf_size(ai), 10000);
    int match = 0;
    for (int i = 0; i < (int) (buf_size(ai)); i++) {
        match += ai[i] == i;
    }
    ck_assert_uint_eq(match, 10000);
    buf_free(ai);
}
END_TEST

START_TEST(test_grow_trunc)
{
    long *ai = 0;
    buf_grow(ai, 1000);
    ck_assert_uint_eq(buf_capacity(ai), 1000);
    ck_assert_uint_eq(buf_size(ai), 0);
    buf_trunc(ai, 100);
    ck_assert_uint_eq(buf_capacity(ai), 100);
    buf_free(ai);
}
END_TEST

START_TEST(test_pop)
{
    float *a = 0;

    buf_push(a, 1.1);
    buf_push(a, 1.2);
    buf_push(a, 1.3);
    buf_push(a, 1.4);
    ck_assert_uint_eq(buf_size(a), 4);
    ck_assert(buf_pop(a) == (float) 1.4f);
    buf_trunc(a, 3);
    ck_assert_uint_eq(buf_size(a), 3);
    ck_assert(buf_pop(a) == (float) 1.3f);
    ck_assert(buf_pop(a) == (float) 1.2f);
    ck_assert(buf_pop(a) == (float) 1.1f);
    ck_assert(buf_size(a) == 0);
    buf_free(a);
}
END_TEST

int
main(void)
{
    Suite *suite = suite_create("Buffer");
    TCase *tc = tcase_create("Basic operations");

    tcase_add_test(tc, test_init);
    tcase_add_test(tc, test_null);
    tcase_add_test(tc, test_operators);
    tcase_add_test(tc, test_grow_trunc);
    tcase_add_test(tc, test_pop);

    suite_add_tcase(suite, tc);

    SRunner *runner = srunner_create(suite);
    srunner_run_all(runner, CK_VERBOSE);

    int failed = srunner_ntests_failed(runner);

    srunner_free(runner);
    return failed != 0;
}