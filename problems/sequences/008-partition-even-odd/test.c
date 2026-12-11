#include "unity.h"
#include "solution.h"
#include <stdint.h>
#include <string.h>

void setUp(void) {}
void tearDown(void) {}

static void verify_partition(usize* a, usize n, usize expected_count)
{
  usize original[n ? n : 1];

  if(n != 0)
    memcpy(original, a, n * sizeof(usize));

  usize k = partition_even(a, n);

  TEST_ASSERT_EQUAL_UINT64(expected_count, k);
  TEST_ASSERT_TRUE(k <= n);

  /* Verify partition. */
  for(usize i = 0; i < k; ++i)
    TEST_ASSERT_EQUAL_UINT64(0, a[i] % 2);

  for(usize i = k; i < n; ++i)
    TEST_ASSERT_EQUAL_UINT64(1, a[i] % 2);

  /* Verify preservation of multiplicity. */
  for(usize i = 0; i < n; ++i)
  {
    usize before = 0;
    usize after  = 0;

    for(usize j = 0; j < n; ++j)
    {
      if(original[j] == original[i])
        ++before;

      if(a[j] == original[i])
        ++after;
    }

    TEST_ASSERT_EQUAL_UINT64(before, after);
  }
}

void test_partition_empty(void)
{
  usize a[] = {42};

  verify_partition(a, 0, 0);

  TEST_ASSERT_EQUAL_UINT64(42, a[0]);
}

void test_partition_single_even(void)
{
  usize a[] = {8};

  verify_partition(a, 1, 1);
}

void test_partition_single_odd(void)
{
  usize a[] = {7};

  verify_partition(a, 1, 0);
}

void test_partition_single_zero(void)
{
  usize a[] = {0};

  verify_partition(a, 1, 1);
}

void test_partition_all_even(void)
{
  usize a[] = {2, 4, 6, 8, 10};

  verify_partition(a, 5, 5);
}

void test_partition_all_odd(void)
{
  usize a[] = {1, 3, 5, 7, 9};

  verify_partition(a, 5, 0);
}

void test_partition_already_partitioned(void)
{
  usize a[] = {2, 4, 6, 1, 3, 5};

  verify_partition(a, 6, 3);
}

void test_partition_reverse_partitioned(void)
{
  usize a[] = {1, 3, 5, 2, 4, 6};

  verify_partition(a, 6, 3);
}

void test_partition_alternating_odd_first(void)
{
  usize a[] = {1, 2, 3, 4, 5, 6};

  verify_partition(a, 6, 3);
}

void test_partition_alternating_even_first(void)
{
  usize a[] = {2, 1, 4, 3, 6, 5};

  verify_partition(a, 6, 3);
}

void test_partition_single_even_among_odds(void)
{
  usize a[] = {1, 3, 8, 5, 7};

  verify_partition(a, 5, 1);
}

void test_partition_single_odd_among_evens(void)
{
  usize a[] = {2, 4, 7, 6, 8};

  verify_partition(a, 5, 4);
}

void test_partition_duplicates(void)
{
  usize a[] = {3, 2, 3, 2, 2, 5, 5};

  verify_partition(a, 7, 3);
}

void test_partition_multiple_zeros(void)
{
  usize a[] = {1, 0, 3, 0, 2, 0, 5};

  verify_partition(a, 7, 4);
}

void test_partition_all_zeros(void)
{
  usize a[] = {0, 0, 0, 0};

  verify_partition(a, 4, 4);
}

void test_partition_unsigned_limits(void)
{
  usize a[] = {SIZE_MAX, SIZE_MAX - 1, 0, 1, 2};

  verify_partition(a, 5, 3);
}

void test_partition_unsorted(void)
{
  usize a[] = {9, 4, 7, 2, 8, 1, 6, 3, 5};

  verify_partition(a, 9, 4);
}

void test_partition_partial_sequence(void)
{
  usize a[] = {1, 2, 3, 4, 99, 42};

  verify_partition(a, 4, 2);

  TEST_ASSERT_EQUAL_UINT64(99, a[4]);
  TEST_ASSERT_EQUAL_UINT64(42, a[5]);
}

void test_partition_subarray(void)
{
  usize a[] = {99, 1, 2, 3, 4, 42};

  verify_partition(a + 1, 4, 2);

  TEST_ASSERT_EQUAL_UINT64(99, a[0]);
  TEST_ASSERT_EQUAL_UINT64(42, a[5]);
}

void test_partition_repeated_application(void)
{
  usize a[] = {3, 2, 7, 4, 1, 6, 8, 5};

  verify_partition(a, 8, 4);
  verify_partition(a, 8, 4);
}

int main(void)
{
  UNITY_BEGIN();

  RUN_TEST(test_partition_empty);
  RUN_TEST(test_partition_single_even);
  RUN_TEST(test_partition_single_odd);
  RUN_TEST(test_partition_single_zero);
  RUN_TEST(test_partition_all_even);
  RUN_TEST(test_partition_all_odd);
  RUN_TEST(test_partition_already_partitioned);
  RUN_TEST(test_partition_reverse_partitioned);
  RUN_TEST(test_partition_alternating_odd_first);
  RUN_TEST(test_partition_alternating_even_first);
  RUN_TEST(test_partition_single_even_among_odds);
  RUN_TEST(test_partition_single_odd_among_evens);
  RUN_TEST(test_partition_duplicates);
  RUN_TEST(test_partition_multiple_zeros);
  RUN_TEST(test_partition_all_zeros);
  RUN_TEST(test_partition_unsigned_limits);
  RUN_TEST(test_partition_unsorted);
  RUN_TEST(test_partition_partial_sequence);
  RUN_TEST(test_partition_subarray);
  RUN_TEST(test_partition_repeated_application);

  return UNITY_END();
}
