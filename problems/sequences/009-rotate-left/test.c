#include "unity.h"
#include "solution.h"
#include <stdint.h>

void setUp(void) {}
void tearDown(void) {}

void test_rotate_empty(void)
{
  usize a[] = {42};

  rotate_left(a, 0, 5);

  TEST_ASSERT_EQUAL_UINT64(42, a[0]);
}

void test_rotate_single_element(void)
{
  usize a[] = {42};

  rotate_left(a, 1, 7);

  TEST_ASSERT_EQUAL_UINT64(42, a[0]);
}

void test_rotate_zero_positions(void)
{
  usize a[]        = {1, 2, 3, 4, 5};
  usize expected[] = {1, 2, 3, 4, 5};

  rotate_left(a, 5, 0);

  TEST_ASSERT_EQUAL_UINT64_ARRAY(expected, a, 5);
}

void test_rotate_one_position(void)
{
  usize a[]        = {1, 2, 3, 4, 5};
  usize expected[] = {2, 3, 4, 5, 1};

  rotate_left(a, 5, 1);

  TEST_ASSERT_EQUAL_UINT64_ARRAY(expected, a, 5);
}

void test_rotate_two_positions(void)
{
  usize a[]        = {1, 2, 3, 4, 5};
  usize expected[] = {3, 4, 5, 1, 2};

  rotate_left(a, 5, 2);

  TEST_ASSERT_EQUAL_UINT64_ARRAY(expected, a, 5);
}

void test_rotate_n_minus_one(void)
{
  usize a[]        = {1, 2, 3, 4, 5};
  usize expected[] = {5, 1, 2, 3, 4};

  rotate_left(a, 5, 4);

  TEST_ASSERT_EQUAL_UINT64_ARRAY(expected, a, 5);
}

void test_rotate_exactly_n(void)
{
  usize a[]        = {1, 2, 3, 4, 5};
  usize expected[] = {1, 2, 3, 4, 5};

  rotate_left(a, 5, 5);

  TEST_ASSERT_EQUAL_UINT64_ARRAY(expected, a, 5);
}

void test_rotate_greater_than_n(void)
{
  usize a[]        = {1, 2, 3, 4, 5};
  usize expected[] = {3, 4, 5, 1, 2};

  rotate_left(a, 5, 7);

  TEST_ASSERT_EQUAL_UINT64_ARRAY(expected, a, 5);
}

void test_rotate_multiple_of_n(void)
{
  usize a[]        = {1, 2, 3, 4, 5};
  usize expected[] = {1, 2, 3, 4, 5};

  rotate_left(a, 5, 25);

  TEST_ASSERT_EQUAL_UINT64_ARRAY(expected, a, 5);
}

void test_rotate_two_elements(void)
{
  usize a[]        = {1, 2};
  usize expected[] = {2, 1};

  rotate_left(a, 2, 1);

  TEST_ASSERT_EQUAL_UINT64_ARRAY(expected, a, 2);
}

void test_rotate_single_cycle(void)
{
  /* gcd(7, 3) = 1 */
  usize a[]        = {1, 2, 3, 4, 5, 6, 7};
  usize expected[] = {4, 5, 6, 7, 1, 2, 3};

  rotate_left(a, 7, 3);

  TEST_ASSERT_EQUAL_UINT64_ARRAY(expected, a, 7);
}

void test_rotate_two_cycles(void)
{
  /* gcd(6, 2) = 2 */
  usize a[]        = {1, 2, 3, 4, 5, 6};
  usize expected[] = {3, 4, 5, 6, 1, 2};

  rotate_left(a, 6, 2);

  TEST_ASSERT_EQUAL_UINT64_ARRAY(expected, a, 6);
}

void test_rotate_three_cycles(void)
{
  /* gcd(9, 3) = 3 */
  usize a[]        = {1, 2, 3, 4, 5, 6, 7, 8, 9};
  usize expected[] = {4, 5, 6, 7, 8, 9, 1, 2, 3};

  rotate_left(a, 9, 3);

  TEST_ASSERT_EQUAL_UINT64_ARRAY(expected, a, 9);
}

void test_rotate_four_cycles(void)
{
  /* gcd(12, 8) = 4 */
  usize a[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12};

  usize expected[] = {9, 10, 11, 12, 1, 2, 3, 4, 5, 6, 7, 8};

  rotate_left(a, 12, 8);

  TEST_ASSERT_EQUAL_UINT64_ARRAY(expected, a, 12);
}

void test_rotate_equal_intervals(void)
{
  usize a[]        = {1, 2, 3, 4, 5, 6};
  usize expected[] = {4, 5, 6, 1, 2, 3};

  rotate_left(a, 6, 3);

  TEST_ASSERT_EQUAL_UINT64_ARRAY(expected, a, 6);
}

void test_rotate_longer_left_interval(void)
{
  usize a[]        = {1, 2, 3, 4, 5, 6, 7};
  usize expected[] = {6, 7, 1, 2, 3, 4, 5};

  rotate_left(a, 7, 5);

  TEST_ASSERT_EQUAL_UINT64_ARRAY(expected, a, 7);
}

void test_rotate_duplicates(void)
{
  usize a[]        = {1, 2, 1, 3, 2, 1};
  usize expected[] = {1, 3, 2, 1, 1, 2};

  rotate_left(a, 6, 2);

  TEST_ASSERT_EQUAL_UINT64_ARRAY(expected, a, 6);
}

void test_rotate_all_equal(void)
{
  usize a[]        = {5, 5, 5, 5, 5};
  usize expected[] = {5, 5, 5, 5, 5};

  rotate_left(a, 5, 3);

  TEST_ASSERT_EQUAL_UINT64_ARRAY(expected, a, 5);
}

void test_rotate_unsorted(void)
{
  usize a[]        = {9, 2, 7, 1, 8, 3};
  usize expected[] = {1, 8, 3, 9, 2, 7};

  rotate_left(a, 6, 3);

  TEST_ASSERT_EQUAL_UINT64_ARRAY(expected, a, 6);
}

void test_rotate_unsigned_limits(void)
{
  usize a[]        = {0, SIZE_MAX, 1, SIZE_MAX - 1};
  usize expected[] = {1, SIZE_MAX - 1, 0, SIZE_MAX};

  rotate_left(a, 4, 2);

  TEST_ASSERT_EQUAL_UINT64_ARRAY(expected, a, 4);
}

void test_rotate_maximum_k(void)
{
  usize a[]        = {1, 2, 3, 4};
  usize expected[] = {4, 1, 2, 3};

  rotate_left(a, 4, SIZE_MAX);

  TEST_ASSERT_EQUAL_UINT64_ARRAY(expected, a, 4);
}

void test_rotate_partial_sequence(void)
{
  usize a[]        = {1, 2, 3, 4, 99, 42};
  usize expected[] = {3, 4, 1, 2, 99, 42};

  rotate_left(a, 4, 2);

  TEST_ASSERT_EQUAL_UINT64_ARRAY(expected, a, 6);
}

void test_rotate_subarray(void)
{
  usize a[]        = {99, 1, 2, 3, 4, 42};
  usize expected[] = {99, 3, 4, 1, 2, 42};

  rotate_left(a + 1, 4, 2);

  TEST_ASSERT_EQUAL_UINT64_ARRAY(expected, a, 6);
}

void test_rotate_composition(void)
{
  usize a[]        = {1, 2, 3, 4, 5, 6, 7};
  usize expected[] = {6, 7, 1, 2, 3, 4, 5};

  rotate_left(a, 7, 2);
  rotate_left(a, 7, 3);

  TEST_ASSERT_EQUAL_UINT64_ARRAY(expected, a, 7);
}

void test_rotate_inverse(void)
{
  usize a[]        = {1, 2, 3, 4, 5, 6, 7};
  usize expected[] = {1, 2, 3, 4, 5, 6, 7};

  rotate_left(a, 7, 3);
  rotate_left(a, 7, 4);

  TEST_ASSERT_EQUAL_UINT64_ARRAY(expected, a, 7);
}

int main(void)
{
  UNITY_BEGIN();

  RUN_TEST(test_rotate_empty);
  RUN_TEST(test_rotate_single_element);
  RUN_TEST(test_rotate_zero_positions);
  RUN_TEST(test_rotate_one_position);
  RUN_TEST(test_rotate_two_positions);
  RUN_TEST(test_rotate_n_minus_one);
  RUN_TEST(test_rotate_exactly_n);
  RUN_TEST(test_rotate_greater_than_n);
  RUN_TEST(test_rotate_multiple_of_n);
  RUN_TEST(test_rotate_two_elements);
  RUN_TEST(test_rotate_single_cycle);
  RUN_TEST(test_rotate_two_cycles);
  RUN_TEST(test_rotate_three_cycles);
  RUN_TEST(test_rotate_four_cycles);
  RUN_TEST(test_rotate_equal_intervals);
  RUN_TEST(test_rotate_longer_left_interval);
  RUN_TEST(test_rotate_duplicates);
  RUN_TEST(test_rotate_all_equal);
  RUN_TEST(test_rotate_unsorted);
  RUN_TEST(test_rotate_unsigned_limits);
  RUN_TEST(test_rotate_maximum_k);
  RUN_TEST(test_rotate_partial_sequence);
  RUN_TEST(test_rotate_subarray);
  RUN_TEST(test_rotate_composition);
  RUN_TEST(test_rotate_inverse);

  return UNITY_END();
}
