#include "unity.h"
#include "solution.h"
#include <stdint.h>
#include <string.h>

void setUp(void) {}
void tearDown(void) {}

static void verify_partition(usize* a, usize n, usize pivot, usize expected_k)
{
  usize original[n ? n : 1];

  if(n != 0)
    memcpy(original, a, n * sizeof(usize));

  usize k = partition(a, n, pivot);

  TEST_ASSERT_EQUAL_UINT64(expected_k, k);
  TEST_ASSERT_TRUE(k <= n);

  /* Verify left partition. */
  for(usize i = 0; i < k; ++i)
    TEST_ASSERT_TRUE(a[i] < pivot);

  /* Verify right partition. */
  for(usize i = k; i < n; ++i)
    TEST_ASSERT_TRUE(a[i] >= pivot);

  /* Verify element preservation and multiplicity. */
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

  verify_partition(a, 0, 5, 0);

  TEST_ASSERT_EQUAL_UINT64(42, a[0]);
}

void test_partition_single_less(void)
{
  usize a[] = {3};

  verify_partition(a, 1, 5, 1);
}

void test_partition_single_equal(void)
{
  usize a[] = {5};

  verify_partition(a, 1, 5, 0);
}

void test_partition_single_greater(void)
{
  usize a[] = {7};

  verify_partition(a, 1, 5, 0);
}

void test_partition_all_less(void)
{
  usize a[] = {1, 2, 3, 4};

  verify_partition(a, 4, 5, 4);
}

void test_partition_all_greater(void)
{
  usize a[] = {6, 7, 8, 9};

  verify_partition(a, 4, 5, 0);
}

void test_partition_all_equal_to_pivot(void)
{
  usize a[] = {5, 5, 5, 5};

  verify_partition(a, 4, 5, 0);
}

void test_partition_already_partitioned(void)
{
  usize a[] = {1, 3, 2, 5, 8, 7};

  verify_partition(a, 6, 5, 3);
}

void test_partition_reverse_partitioned(void)
{
  usize a[] = {8, 7, 5, 1, 2, 3};

  verify_partition(a, 6, 5, 3);
}

void test_partition_alternating(void)
{
  usize a[] = {7, 1, 8, 2, 9, 3};

  verify_partition(a, 6, 5, 3);
}

void test_partition_unsorted(void)
{
  usize a[] = {7, 2, 9, 4, 1, 5, 8};

  verify_partition(a, 7, 5, 3);
}

void test_partition_pivot_absent(void)
{
  usize a[] = {9, 2, 7, 1, 8, 3};

  verify_partition(a, 6, 5, 3);
}

void test_partition_duplicate_pivots(void)
{
  usize a[] = {5, 2, 5, 1, 5, 7, 5};

  verify_partition(a, 7, 5, 2);
}

void test_partition_duplicates_both_partitions(void)
{
  usize a[] = {2, 8, 2, 8, 3, 3, 7, 7};

  verify_partition(a, 8, 5, 4);
}

void test_partition_single_less_among_greater(void)
{
  usize a[] = {8, 9, 7, 2, 6};

  verify_partition(a, 5, 5, 1);
}

void test_partition_single_greater_among_less(void)
{
  usize a[] = {1, 2, 9, 3, 4};

  verify_partition(a, 5, 5, 4);
}

void test_partition_zero_pivot(void)
{
  usize a[] = {0, 1, 2, 3, 0, 5};

  verify_partition(a, 6, 0, 0);
}

void test_partition_maximum_pivot(void)
{
  usize a[] = {SIZE_MAX, 0, 1, SIZE_MAX - 1, SIZE_MAX};

  verify_partition(a, 5, SIZE_MAX, 3);
}

void test_partition_unsigned_limits(void)
{
  usize a[] = {SIZE_MAX, 0, SIZE_MAX - 1, 1, 5};

  verify_partition(a, 5, 5, 2);
}

void test_partition_partial_sequence(void)
{
  usize a[] = {7, 2, 9, 1, 0, 42};

  verify_partition(a, 4, 5, 2);

  TEST_ASSERT_EQUAL_UINT64(0, a[4]);
  TEST_ASSERT_EQUAL_UINT64(42, a[5]);
}

void test_partition_subarray(void)
{
  usize a[] = {99, 7, 2, 8, 1, 42};

  verify_partition(a + 1, 4, 5, 2);

  TEST_ASSERT_EQUAL_UINT64(99, a[0]);
  TEST_ASSERT_EQUAL_UINT64(42, a[5]);
}

void test_partition_repeated_application(void)
{
  usize a[] = {7, 2, 9, 4, 1, 5, 8};

  verify_partition(a, 7, 5, 3);
  verify_partition(a, 7, 5, 3);
}

int main(void)
{
  UNITY_BEGIN();

  RUN_TEST(test_partition_empty);
  RUN_TEST(test_partition_single_less);
  RUN_TEST(test_partition_single_equal);
  RUN_TEST(test_partition_single_greater);
  RUN_TEST(test_partition_all_less);
  RUN_TEST(test_partition_all_greater);
  RUN_TEST(test_partition_all_equal_to_pivot);
  RUN_TEST(test_partition_already_partitioned);
  RUN_TEST(test_partition_reverse_partitioned);
  RUN_TEST(test_partition_alternating);
  RUN_TEST(test_partition_unsorted);
  RUN_TEST(test_partition_pivot_absent);
  RUN_TEST(test_partition_duplicate_pivots);
  RUN_TEST(test_partition_duplicates_both_partitions);
  RUN_TEST(test_partition_single_less_among_greater);
  RUN_TEST(test_partition_single_greater_among_less);
  RUN_TEST(test_partition_zero_pivot);
  RUN_TEST(test_partition_maximum_pivot);
  RUN_TEST(test_partition_unsigned_limits);
  RUN_TEST(test_partition_partial_sequence);
  RUN_TEST(test_partition_subarray);
  RUN_TEST(test_partition_repeated_application);

  return UNITY_END();
}
