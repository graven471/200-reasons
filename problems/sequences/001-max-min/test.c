#include "solution.h"
#include "unity.h"
#include <stdint.h>

void setUp(void) {}
void tearDown(void) {}

void test_minmax_empty(void)
{
  usize a[] = {42};
  usize min, max;

  TEST_ASSERT_FALSE(minmax(a, 0, &min, &max));
}

void test_minmax_single_element(void)
{
  usize a[] = {42};
  usize min, max;

  TEST_ASSERT_TRUE(minmax(a, 1, &min, &max));
  TEST_ASSERT_EQUAL_UINT64(42, min);
  TEST_ASSERT_EQUAL_UINT64(42, max);
}

void test_minmax_ascending(void)
{
  usize a[] = {1, 2, 3, 4, 5};
  usize min, max;

  TEST_ASSERT_TRUE(minmax(a, 5, &min, &max));
  TEST_ASSERT_EQUAL_UINT64(1, min);
  TEST_ASSERT_EQUAL_UINT64(5, max);
}

void test_minmax_descending(void)
{
  usize a[] = {5, 4, 3, 2, 1};
  usize min, max;

  TEST_ASSERT_TRUE(minmax(a, 5, &min, &max));
  TEST_ASSERT_EQUAL_UINT64(1, min);
  TEST_ASSERT_EQUAL_UINT64(5, max);
}

void test_minmax_equal_elements(void)
{
  usize a[] = {7, 7, 7, 7};
  usize min, max;

  TEST_ASSERT_TRUE(minmax(a, 4, &min, &max));
  TEST_ASSERT_EQUAL_UINT64(7, min);
  TEST_ASSERT_EQUAL_UINT64(7, max);
}

void test_minmax_all_zeros(void)
{
  usize a[] = {0, 0, 0, 0};
  usize min, max;

  TEST_ASSERT_TRUE(minmax(a, 4, &min, &max));
  TEST_ASSERT_EQUAL_UINT64(0, min);
  TEST_ASSERT_EQUAL_UINT64(0, max);
}

void test_minmax_unordered(void)
{
  usize a[] = {4, 2, 9, 1, 7};
  usize min, max;

  TEST_ASSERT_TRUE(minmax(a, 5, &min, &max));
  TEST_ASSERT_EQUAL_UINT64(1, min);
  TEST_ASSERT_EQUAL_UINT64(9, max);
}

void test_minmax_duplicate_extrema(void)
{
  usize a[] = {9, 1, 9, 1, 5};
  usize min, max;

  TEST_ASSERT_TRUE(minmax(a, 5, &min, &max));
  TEST_ASSERT_EQUAL_UINT64(1, min);
  TEST_ASSERT_EQUAL_UINT64(9, max);
}

void test_minmax_unsigned_limits(void)
{
  usize a[] = {42, SIZE_MAX, 0, 7};
  usize min, max;

  TEST_ASSERT_TRUE(minmax(a, 4, &min, &max));
  TEST_ASSERT_EQUAL_UINT64(0, min);
  TEST_ASSERT_EQUAL_UINT64(SIZE_MAX, max);
}

void test_minmax_all_size_max(void)
{
  usize a[] = {SIZE_MAX, SIZE_MAX, SIZE_MAX};
  usize min, max;

  TEST_ASSERT_TRUE(minmax(a, 3, &min, &max));
  TEST_ASSERT_EQUAL_UINT64(SIZE_MAX, min);
  TEST_ASSERT_EQUAL_UINT64(SIZE_MAX, max);
}

void test_minmax_partial_sequence(void)
{
  usize a[] = {3, 5, 2, 0, SIZE_MAX};
  usize min, max;

  TEST_ASSERT_TRUE(minmax(a, 3, &min, &max));
  TEST_ASSERT_EQUAL_UINT64(2, min);
  TEST_ASSERT_EQUAL_UINT64(5, max);
}

int main(void)
{
  UNITY_BEGIN();

  RUN_TEST(test_minmax_empty);
  RUN_TEST(test_minmax_single_element);
  RUN_TEST(test_minmax_ascending);
  RUN_TEST(test_minmax_descending);
  RUN_TEST(test_minmax_equal_elements);
  RUN_TEST(test_minmax_all_zeros);
  RUN_TEST(test_minmax_unordered);
  RUN_TEST(test_minmax_duplicate_extrema);
  RUN_TEST(test_minmax_unsigned_limits);
  RUN_TEST(test_minmax_all_size_max);
  RUN_TEST(test_minmax_partial_sequence);

  return UNITY_END();
}
