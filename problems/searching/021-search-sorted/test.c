#include "unity.h"
#include "solution.h"
#include <stdint.h>

void setUp(void) {}
void tearDown(void) {}

static void verify_match(const usize* a, usize n, usize target)
{
  usize index = search_sorted(a, n, target);

  TEST_ASSERT_TRUE(index < n);
  TEST_ASSERT_EQUAL_UINT64(target, a[index]);
}

void test_search_empty(void)
{
  usize a[] = {42};

  TEST_ASSERT_EQUAL_UINT64(SIZE_MAX, search_sorted(a, 0, 42));
}

void test_search_single_present(void)
{
  usize a[] = {42};

  TEST_ASSERT_EQUAL_UINT64(0, search_sorted(a, 1, 42));
}

void test_search_single_absent(void)
{
  usize a[] = {42};

  TEST_ASSERT_EQUAL_UINT64(SIZE_MAX, search_sorted(a, 1, 7));
}

void test_search_two_first(void)
{
  usize a[] = {2, 5};

  TEST_ASSERT_EQUAL_UINT64(0, search_sorted(a, 2, 2));
}

void test_search_two_last(void)
{
  usize a[] = {2, 5};

  TEST_ASSERT_EQUAL_UINT64(1, search_sorted(a, 2, 5));
}

void test_search_two_absent(void)
{
  usize a[] = {2, 5};

  TEST_ASSERT_EQUAL_UINT64(SIZE_MAX, search_sorted(a, 2, 3));
}

void test_search_first(void)
{
  usize a[] = {1, 3, 5, 7, 9};

  TEST_ASSERT_EQUAL_UINT64(0, search_sorted(a, 5, 1));
}

void test_search_last(void)
{
  usize a[] = {1, 3, 5, 7, 9};

  TEST_ASSERT_EQUAL_UINT64(4, search_sorted(a, 5, 9));
}

void test_search_middle(void)
{
  usize a[] = {1, 3, 5, 7, 9};

  TEST_ASSERT_EQUAL_UINT64(2, search_sorted(a, 5, 5));
}

void test_search_even_length(void)
{
  usize a[] = {2, 4, 6, 8, 10, 12};

  TEST_ASSERT_EQUAL_UINT64(4, search_sorted(a, 6, 10));
}

void test_search_before_first(void)
{
  usize a[] = {5, 6, 8, 9};

  TEST_ASSERT_EQUAL_UINT64(SIZE_MAX, search_sorted(a, 4, 3));
}

void test_search_after_last(void)
{
  usize a[] = {5, 6, 8, 9};

  TEST_ASSERT_EQUAL_UINT64(SIZE_MAX, search_sorted(a, 4, 12));
}

void test_search_missing_interior(void)
{
  usize a[] = {1, 3, 5, 7, 9};

  TEST_ASSERT_EQUAL_UINT64(SIZE_MAX, search_sorted(a, 5, 6));
}

void test_search_all_equal_present(void)
{
  usize a[] = {7, 7, 7, 7, 7};

  verify_match(a, 5, 7);
}

void test_search_all_equal_absent(void)
{
  usize a[] = {7, 7, 7, 7, 7};

  TEST_ASSERT_EQUAL_UINT64(SIZE_MAX, search_sorted(a, 5, 8));
}

void test_search_duplicate_beginning(void)
{
  usize a[] = {2, 2, 2, 5, 7};

  verify_match(a, 5, 2);
}

void test_search_duplicate_middle(void)
{
  usize a[] = {1, 3, 3, 3, 5};

  verify_match(a, 5, 3);
}

void test_search_duplicate_end(void)
{
  usize a[] = {1, 2, 5, 5, 5};

  verify_match(a, 5, 5);
}

void test_search_zero(void)
{
  usize a[] = {0, 1, 2, 3};

  TEST_ASSERT_EQUAL_UINT64(0, search_sorted(a, 4, 0));
}

void test_search_unsigned_limits(void)
{
  usize a[] = {0, 1, SIZE_MAX - 1, SIZE_MAX};

  TEST_ASSERT_EQUAL_UINT64(3, search_sorted(a, 4, SIZE_MAX));

  TEST_ASSERT_EQUAL_UINT64(2, search_sorted(a, 4, SIZE_MAX - 1));
}

void test_search_maximum_target_absent(void)
{
  usize a[] = {0, 1, 2, SIZE_MAX - 1};

  TEST_ASSERT_EQUAL_UINT64(SIZE_MAX, search_sorted(a, 4, SIZE_MAX));
}

void test_search_partial_sequence(void)
{
  usize a[] = {1, 2, 3, 4, 5};

  TEST_ASSERT_EQUAL_UINT64(SIZE_MAX, search_sorted(a, 3, 4));

  TEST_ASSERT_EQUAL_UINT64(2, search_sorted(a, 3, 3));
}

void test_search_subarray(void)
{
  usize a[] = {1, 3, 5, 7, 9, 11};

  TEST_ASSERT_EQUAL_UINT64(2, search_sorted(a + 1, 4, 7));
  TEST_ASSERT_EQUAL_UINT64(SIZE_MAX, search_sorted(a + 1, 4, 1));
}

void test_search_preserve_input(void)
{
  usize a[]        = {1, 3, 5, 7, 9};
  usize expected[] = {1, 3, 5, 7, 9};

  TEST_ASSERT_EQUAL_UINT64(3, search_sorted(a, 5, 7));
  TEST_ASSERT_EQUAL_UINT64_ARRAY(expected, a, 5);
}

void test_search_large_present(void)
{
  enum
  {
    N = 1024
  };

  usize a[N];

  for(usize i = 0; i < N; ++i)
    a[i] = i * 2;

  for(usize i = 0; i < N; ++i)
    TEST_ASSERT_EQUAL_UINT64(i, search_sorted(a, N, i * 2));
}

void test_search_large_absent(void)
{
  enum
  {
    N = 1024
  };

  usize a[N];

  for(usize i = 0; i < N; ++i)
    a[i] = i * 2;

  for(usize i = 0; i < N; ++i)
    TEST_ASSERT_EQUAL_UINT64(SIZE_MAX, search_sorted(a, N, i * 2 + 1));
}

void test_search_various_lengths(void)
{
  enum
  {
    N = 128
  };

  usize a[N];

  for(usize i = 0; i < N; ++i)
    a[i] = i * 3;

  for(usize n = 0; n <= N; ++n)
  {
    for(usize i = 0; i < n; ++i)
      TEST_ASSERT_EQUAL_UINT64(i, search_sorted(a, n, a[i]));
  }
}

int main(void)
{
  UNITY_BEGIN();

  RUN_TEST(test_search_empty);
  RUN_TEST(test_search_single_present);
  RUN_TEST(test_search_single_absent);
  RUN_TEST(test_search_two_first);
  RUN_TEST(test_search_two_last);
  RUN_TEST(test_search_two_absent);
  RUN_TEST(test_search_first);
  RUN_TEST(test_search_last);
  RUN_TEST(test_search_middle);
  RUN_TEST(test_search_even_length);
  RUN_TEST(test_search_before_first);
  RUN_TEST(test_search_after_last);
  RUN_TEST(test_search_missing_interior);
  RUN_TEST(test_search_all_equal_present);
  RUN_TEST(test_search_all_equal_absent);
  RUN_TEST(test_search_duplicate_beginning);
  RUN_TEST(test_search_duplicate_middle);
  RUN_TEST(test_search_duplicate_end);
  RUN_TEST(test_search_zero);
  RUN_TEST(test_search_unsigned_limits);
  RUN_TEST(test_search_maximum_target_absent);
  RUN_TEST(test_search_partial_sequence);
  RUN_TEST(test_search_subarray);
  RUN_TEST(test_search_preserve_input);
  RUN_TEST(test_search_large_present);
  RUN_TEST(test_search_large_absent);
  RUN_TEST(test_search_various_lengths);

  return UNITY_END();
}
