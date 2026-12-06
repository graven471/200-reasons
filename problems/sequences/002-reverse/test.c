#include "002-reverse/solution.h"
#include "unity.h"
#include <stdint.h>

void setUp(void) {}
void tearDown(void) {}


void test_reverse_empty(void)
{
  usize a[] = {42};

  reverse(a, 0);

  TEST_ASSERT_EQUAL_UINT64(42, a[0]);
}

void test_reverse_single_element(void)
{
  usize a[] = {42};

  reverse(a, 1);

  TEST_ASSERT_EQUAL_UINT64(42, a[0]);
}

void test_reverse_two_elements(void)
{
  usize a[]        = {1, 2};
  usize expected[] = {2, 1};

  reverse(a, 2);

  TEST_ASSERT_EQUAL_UINT64_ARRAY(expected, a, 2);
}

void test_reverse_even_length(void)
{
  usize a[]        = {1, 2, 3, 4, 5, 6};
  usize expected[] = {6, 5, 4, 3, 2, 1};

  reverse(a, 6);

  TEST_ASSERT_EQUAL_UINT64_ARRAY(expected, a, 6);
}

void test_reverse_odd_length(void)
{
  usize a[]        = {1, 2, 3, 4, 5};
  usize expected[] = {5, 4, 3, 2, 1};

  reverse(a, 5);

  TEST_ASSERT_EQUAL_UINT64_ARRAY(expected, a, 5);
}

void test_reverse_duplicate_elements(void)
{
  usize a[]        = {1, 2, 2, 3, 1, 4};
  usize expected[] = {4, 1, 3, 2, 2, 1};

  reverse(a, 6);

  TEST_ASSERT_EQUAL_UINT64_ARRAY(expected, a, 6);
}

void test_reverse_all_equal(void)
{
  usize a[]        = {7, 7, 7, 7};
  usize expected[] = {7, 7, 7, 7};

  reverse(a, 4);

  TEST_ASSERT_EQUAL_UINT64_ARRAY(expected, a, 4);
}

void test_reverse_unsigned_limits(void)
{
  usize a[]        = {0, SIZE_MAX, 42, 1};
  usize expected[] = {1, 42, SIZE_MAX, 0};

  reverse(a, 4);

  TEST_ASSERT_EQUAL_UINT64_ARRAY(expected, a, 4);
}

void test_reverse_partial_sequence(void)
{
  usize a[]        = {1, 2, 3, 4, 5, 6};
  usize expected[] = {3, 2, 1, 4, 5, 6};

  reverse(a, 3);

  TEST_ASSERT_EQUAL_UINT64_ARRAY(expected, a, 6);
}

void test_reverse_subarray(void)
{
  usize a[]        = {1, 2, 3, 4, 5, 6};
  usize expected[] = {1, 5, 4, 3, 2, 6};

  reverse(a + 1, 4);

  TEST_ASSERT_EQUAL_UINT64_ARRAY(expected, a, 6);
}

void test_reverse_twice(void)
{
  usize a[]        = {9, 2, 7, 4, 1};
  usize expected[] = {9, 2, 7, 4, 1};

  reverse(a, 5);
  reverse(a, 5);

  TEST_ASSERT_EQUAL_UINT64_ARRAY(expected, a, 5);
}

int main(void)
{
  UNITY_BEGIN();

  RUN_TEST(test_reverse_empty);
  RUN_TEST(test_reverse_single_element);
  RUN_TEST(test_reverse_two_elements);
  RUN_TEST(test_reverse_even_length);
  RUN_TEST(test_reverse_odd_length);
  RUN_TEST(test_reverse_duplicate_elements);
  RUN_TEST(test_reverse_all_equal);
  RUN_TEST(test_reverse_unsigned_limits);
  RUN_TEST(test_reverse_partial_sequence);
  RUN_TEST(test_reverse_subarray);
  RUN_TEST(test_reverse_twice);

  return UNITY_END();
}
