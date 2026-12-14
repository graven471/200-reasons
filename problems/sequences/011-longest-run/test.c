#include "unity.h"
#include "solution.h"
#include <stdint.h>

void setUp(void) {}
void tearDown(void) {}

void test_longest_run_empty(void)
{
  usize a[] = {42};

  TEST_ASSERT_EQUAL_UINT64(0, longest_run(a, 0));
}

void test_longest_run_single_element(void)
{
  usize a[] = {42};

  TEST_ASSERT_EQUAL_UINT64(1, longest_run(a, 1));
}

void test_longest_run_two_equal(void)
{
  usize a[] = {5, 5};

  TEST_ASSERT_EQUAL_UINT64(2, longest_run(a, 2));
}

void test_longest_run_two_distinct(void)
{
  usize a[] = {5, 3};

  TEST_ASSERT_EQUAL_UINT64(1, longest_run(a, 2));
}

void test_longest_run_all_equal(void)
{
  usize a[] = {7, 7, 7, 7, 7};

  TEST_ASSERT_EQUAL_UINT64(5, longest_run(a, 5));
}

void test_longest_run_all_distinct(void)
{
  usize a[] = {5, 3, 1, 4, 2};

  TEST_ASSERT_EQUAL_UINT64(1, longest_run(a, 5));
}

void test_longest_run_at_beginning(void)
{
  usize a[] = {2, 2, 2, 2, 3, 4, 4};

  TEST_ASSERT_EQUAL_UINT64(4, longest_run(a, 7));
}

void test_longest_run_at_middle(void)
{
  usize a[] = {1, 1, 2, 2, 2, 3};

  TEST_ASSERT_EQUAL_UINT64(3, longest_run(a, 6));
}

void test_longest_run_at_end(void)
{
  usize a[] = {1, 1, 2, 3, 3, 3, 3};

  TEST_ASSERT_EQUAL_UINT64(4, longest_run(a, 7));
}

void test_longest_run_alternating(void)
{
  usize a[] = {1, 2, 1, 2, 1, 2};

  TEST_ASSERT_EQUAL_UINT64(1, longest_run(a, 6));
}

void test_longest_run_separated_equal_elements(void)
{
  usize a[] = {2, 2, 5, 2, 2};

  TEST_ASSERT_EQUAL_UINT64(2, longest_run(a, 5));
}

void test_longest_run_equal_length_runs(void)
{
  usize a[] = {1, 1, 2, 2, 3, 3};

  TEST_ASSERT_EQUAL_UINT64(2, longest_run(a, 6));
}

void test_longest_run_increasing_lengths(void)
{
  usize a[] = {1, 2, 2, 3, 3, 3, 4, 4, 4, 4};

  TEST_ASSERT_EQUAL_UINT64(4, longest_run(a, 10));
}

void test_longest_run_decreasing_lengths(void)
{
  usize a[] = {1, 1, 1, 1, 2, 2, 2, 3, 3, 4};

  TEST_ASSERT_EQUAL_UINT64(4, longest_run(a, 10));
}

void test_longest_run_multiple_runs(void)
{
  usize a[] = {2, 2, 5, 5, 5, 5, 3, 3, 2, 2};

  TEST_ASSERT_EQUAL_UINT64(4, longest_run(a, 10));
}

void test_longest_run_zeros(void)
{
  usize a[] = {1, 0, 0, 0, 0, 2, 2};

  TEST_ASSERT_EQUAL_UINT64(4, longest_run(a, 7));
}

void test_longest_run_all_zeros(void)
{
  usize a[] = {0, 0, 0, 0, 0};

  TEST_ASSERT_EQUAL_UINT64(5, longest_run(a, 5));
}

void test_longest_run_unsigned_limits(void)
{
  usize a[] = {0, SIZE_MAX, SIZE_MAX, SIZE_MAX, SIZE_MAX - 1, SIZE_MAX - 1};

  TEST_ASSERT_EQUAL_UINT64(3, longest_run(a, 6));
}

void test_longest_run_preserve_input(void)
{
  usize a[]        = {3, 3, 1, 1, 1, 2};
  usize expected[] = {3, 3, 1, 1, 1, 2};

  TEST_ASSERT_EQUAL_UINT64(3, longest_run(a, 6));
  TEST_ASSERT_EQUAL_UINT64_ARRAY(expected, a, 6);
}

void test_longest_run_partial_sequence(void)
{
  usize a[] = {1, 1, 2, 2, 2, 2, 2};

  TEST_ASSERT_EQUAL_UINT64(2, longest_run(a, 4));
}

void test_longest_run_subarray(void)
{
  usize a[] = {5, 5, 5, 5, 3, 3, 3, 3};

  TEST_ASSERT_EQUAL_UINT64(2, longest_run(a + 2, 4));
}

void test_longest_run_large_sequence(void)
{
  enum
  {
    N = 1024
  };

  usize a[N];

  for(usize i = 0; i < N; ++i)
    a[i] = 42;

  TEST_ASSERT_EQUAL_UINT64(N, longest_run(a, N));
}

int main(void)
{
  UNITY_BEGIN();

  RUN_TEST(test_longest_run_empty);
  RUN_TEST(test_longest_run_single_element);
  RUN_TEST(test_longest_run_two_equal);
  RUN_TEST(test_longest_run_two_distinct);
  RUN_TEST(test_longest_run_all_equal);
  RUN_TEST(test_longest_run_all_distinct);
  RUN_TEST(test_longest_run_at_beginning);
  RUN_TEST(test_longest_run_at_middle);
  RUN_TEST(test_longest_run_at_end);
  RUN_TEST(test_longest_run_alternating);
  RUN_TEST(test_longest_run_separated_equal_elements);
  RUN_TEST(test_longest_run_equal_length_runs);
  RUN_TEST(test_longest_run_increasing_lengths);
  RUN_TEST(test_longest_run_decreasing_lengths);
  RUN_TEST(test_longest_run_multiple_runs);
  RUN_TEST(test_longest_run_zeros);
  RUN_TEST(test_longest_run_all_zeros);
  RUN_TEST(test_longest_run_unsigned_limits);
  RUN_TEST(test_longest_run_preserve_input);
  RUN_TEST(test_longest_run_partial_sequence);
  RUN_TEST(test_longest_run_subarray);
  RUN_TEST(test_longest_run_large_sequence);

  return UNITY_END();
}
