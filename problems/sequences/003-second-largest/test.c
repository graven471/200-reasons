#include "003-second-largest/solution.h"
#include "common.h"
#include "unity_internals.h"
#include "unity.h"
#include <stdint.h>

void setUp(void) {}
void tearDown(void) {}

void test_second_largest_empty(void)
{
  usize a[] = {42};
  usize out;

  TEST_ASSERT_FALSE(second_largest(a, 0, &out));
}

void test_second_largest_single_element(void)
{
  usize a[] = {42};
  usize out;

  TEST_ASSERT_FALSE(second_largest(a, 1, &out));
}

void test_second_largest_two_ascending(void)
{
  usize a[] = {3, 7};
  usize out;

  TEST_ASSERT_TRUE(second_largest(a, 2, &out));
  TEST_ASSERT_EQUAL_UINT64(3, out);
}

void test_second_largest_two_descending(void)
{
  usize a[] = {7, 3};
  usize out;

  TEST_ASSERT_TRUE(second_largest(a, 2, &out));
  TEST_ASSERT_EQUAL_UINT64(3, out);
}

void test_second_largest_two_equal(void)
{
  usize a[] = {7, 7};
  usize out;

  TEST_ASSERT_FALSE(second_largest(a, 2, &out));
}

void test_second_largest_all_equal(void)
{
  usize a[] = {9, 9, 9, 9, 9};
  usize out;

  TEST_ASSERT_FALSE(second_largest(a, 5, &out));
}

void test_second_largest_ascending(void)
{
  usize a[] = {1, 3, 5, 7, 9};
  usize out;

  TEST_ASSERT_TRUE(second_largest(a, 5, &out));
  TEST_ASSERT_EQUAL_UINT64(7, out);
}

void test_second_largest_descending(void)
{
  usize a[] = {9, 7, 5, 3, 1};
  usize out;

  TEST_ASSERT_TRUE(second_largest(a, 5, &out));
  TEST_ASSERT_EQUAL_UINT64(7, out);
}

void test_second_largest_unordered(void)
{
  usize a[] = {1, 5, 9, 7, 8, 3};
  usize out;

  TEST_ASSERT_TRUE(second_largest(a, 6, &out));
  TEST_ASSERT_EQUAL_UINT64(8, out);
}

void test_second_largest_duplicate_maximum(void)
{
  usize a[] = {9, 3, 9, 7, 9};
  usize out;

  TEST_ASSERT_TRUE(second_largest(a, 5, &out));
  TEST_ASSERT_EQUAL_UINT64(7, out);
}

void test_second_largest_duplicate_second(void)
{
  usize a[] = {9, 7, 7, 3, 7};
  usize out;

  TEST_ASSERT_TRUE(second_largest(a, 5, &out));
  TEST_ASSERT_EQUAL_UINT64(7, out);
}

void test_second_largest_late_distinct(void)
{
  usize a[] = {9, 9, 9, 9, 7};
  usize out;

  TEST_ASSERT_TRUE(second_largest(a, 5, &out));
  TEST_ASSERT_EQUAL_UINT64(7, out);
}

void test_second_largest_late_maximum(void)
{
  usize a[] = {7, 7, 7, 7, 9};
  usize out;

  TEST_ASSERT_TRUE(second_largest(a, 5, &out));
  TEST_ASSERT_EQUAL_UINT64(7, out);
}

void test_second_largest_zero(void)
{
  usize a[] = {9, 0, 9};
  usize out;

  TEST_ASSERT_TRUE(second_largest(a, 3, &out));
  TEST_ASSERT_EQUAL_UINT64(0, out);
}

void test_second_largest_all_zeros(void)
{
  usize a[] = {0, 0, 0, 0};
  usize out;

  TEST_ASSERT_FALSE(second_largest(a, 4, &out));
}

void test_second_largest_unsigned_limits(void)
{
  usize a[] = {SIZE_MAX, 0, SIZE_MAX - 1, SIZE_MAX};
  usize out;

  TEST_ASSERT_TRUE(second_largest(a, 4, &out));
  TEST_ASSERT_EQUAL_UINT64(SIZE_MAX - 1, out);
}

void test_second_largest_extreme_pair(void)
{
  usize a[] = {SIZE_MAX, 0};
  usize out;

  TEST_ASSERT_TRUE(second_largest(a, 2, &out));
  TEST_ASSERT_EQUAL_UINT64(0, out);
}

void test_second_largest_partial_sequence(void)
{
  usize a[] = {3, 7, 5, 99, SIZE_MAX};
  usize out;

  TEST_ASSERT_TRUE(second_largest(a, 3, &out));
  TEST_ASSERT_EQUAL_UINT64(5, out);
}

void test_second_largest_input_unchanged(void)
{
  const usize a[]        = {5, 9, 2, 7, 9, 3};
  const usize expected[] = {5, 9, 2, 7, 9, 3};
  usize       out;

  TEST_ASSERT_TRUE(second_largest(a, 6, &out));
  TEST_ASSERT_EQUAL_UINT64(7, out);
  TEST_ASSERT_EQUAL_UINT64_ARRAY(expected, a, 6);
}

int main(void)
{
  UNITY_BEGIN();

  RUN_TEST(test_second_largest_empty);
  RUN_TEST(test_second_largest_single_element);
  RUN_TEST(test_second_largest_two_ascending);
  RUN_TEST(test_second_largest_two_descending);
  RUN_TEST(test_second_largest_two_equal);
  RUN_TEST(test_second_largest_all_equal);
  RUN_TEST(test_second_largest_ascending);
  RUN_TEST(test_second_largest_descending);
  RUN_TEST(test_second_largest_unordered);
  RUN_TEST(test_second_largest_duplicate_maximum);
  RUN_TEST(test_second_largest_duplicate_second);
  RUN_TEST(test_second_largest_late_distinct);
  RUN_TEST(test_second_largest_late_maximum);
  RUN_TEST(test_second_largest_zero);
  RUN_TEST(test_second_largest_all_zeros);
  RUN_TEST(test_second_largest_unsigned_limits);
  RUN_TEST(test_second_largest_extreme_pair);
  RUN_TEST(test_second_largest_partial_sequence);
  RUN_TEST(test_second_largest_input_unchanged);

  return UNITY_END();
}
