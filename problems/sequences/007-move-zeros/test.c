#include "007-move-zeros/solution.h"
#include "unity.h"
#include "common.h"

void setUp(void) {}
void tearDown(void) {}

void test_move_zeros_empty(void)
{
  usize a[] = {42};

  move_zeros(a, 0);

  TEST_ASSERT_EQUAL_UINT64(42, a[0]);
}

void test_move_zeros_single_zero(void)
{
  usize a[] = {0};

  move_zeros(a, 1);

  TEST_ASSERT_EQUAL_UINT64(0, a[0]);
}

void test_move_zeros_single_nonzero(void)
{
  usize a[] = {42};

  move_zeros(a, 1);

  TEST_ASSERT_EQUAL_UINT64(42, a[0]);
}

void test_move_zeros_all_zeros(void)
{
  usize a[]        = {0, 0, 0, 0, 0};
  usize expected[] = {0, 0, 0, 0, 0};

  move_zeros(a, 5);

  TEST_ASSERT_EQUAL_UINT64_ARRAY(expected, a, 5);
}

void test_move_zeros_no_zeros(void)
{
  usize a[]        = {5, 3, 9, 1, 2};
  usize expected[] = {5, 3, 9, 1, 2};

  move_zeros(a, 5);

  TEST_ASSERT_EQUAL_UINT64_ARRAY(expected, a, 5);
}

void test_move_zeros_leading_zeros(void)
{
  usize a[]        = {0, 0, 3, 2, 1};
  usize expected[] = {3, 2, 1, 0, 0};

  move_zeros(a, 5);

  TEST_ASSERT_EQUAL_UINT64_ARRAY(expected, a, 5);
}

void test_move_zeros_trailing_zeros(void)
{
  usize a[]        = {3, 2, 1, 0, 0};
  usize expected[] = {3, 2, 1, 0, 0};

  move_zeros(a, 5);

  TEST_ASSERT_EQUAL_UINT64_ARRAY(expected, a, 5);
}

void test_move_zeros_alternating(void)
{
  usize a[]        = {0, 3, 0, 1, 0, 5, 0, 2};
  usize expected[] = {3, 1, 5, 2, 0, 0, 0, 0};

  move_zeros(a, 8);

  TEST_ASSERT_EQUAL_UINT64_ARRAY(expected, a, 8);
}

void test_move_zeros_consecutive_zeros(void)
{
  usize a[]        = {1, 0, 0, 0, 2, 3};
  usize expected[] = {1, 2, 3, 0, 0, 0};

  move_zeros(a, 6);

  TEST_ASSERT_EQUAL_UINT64_ARRAY(expected, a, 6);
}

void test_move_zeros_duplicate_nonzeros(void)
{
  usize a[]        = {0, 5, 5, 0, 2, 5, 0};
  usize expected[] = {5, 5, 2, 5, 0, 0, 0};

  move_zeros(a, 7);

  TEST_ASSERT_EQUAL_UINT64_ARRAY(expected, a, 7);
}

void test_move_zeros_preserve_order(void)
{
  usize a[]        = {9, 0, 7, 0, 3, 8, 0, 1};
  usize expected[] = {9, 7, 3, 8, 1, 0, 0, 0};

  move_zeros(a, 8);

  TEST_ASSERT_EQUAL_UINT64_ARRAY(expected, a, 8);
}

void test_move_zeros_single_nonzero_among_zeros(void)
{
  usize a[]        = {0, 0, 42, 0, 0};
  usize expected[] = {42, 0, 0, 0, 0};

  move_zeros(a, 5);

  TEST_ASSERT_EQUAL_UINT64_ARRAY(expected, a, 5);
}

void test_move_zeros_unsigned_limits(void)
{
  usize a[]        = {0, SIZE_MAX, 0, 1, SIZE_MAX - 1};
  usize expected[] = {SIZE_MAX, 1, SIZE_MAX - 1, 0, 0};

  move_zeros(a, 5);

  TEST_ASSERT_EQUAL_UINT64_ARRAY(expected, a, 5);
}

void test_move_zeros_partial_sequence(void)
{
  usize a[]        = {0, 3, 0, 2, 99, 42};
  usize expected[] = {3, 2, 0, 0, 99, 42};

  move_zeros(a, 4);

  TEST_ASSERT_EQUAL_UINT64_ARRAY(expected, a, 6);
}

void test_move_zeros_subarray(void)
{
  usize a[]        = {99, 0, 3, 0, 2, 42};
  usize expected[] = {99, 3, 2, 0, 0, 42};

  move_zeros(a + 1, 4);

  TEST_ASSERT_EQUAL_UINT64_ARRAY(expected, a, 6);
}

void test_move_zeros_idempotence(void)
{
  usize a[]        = {0, 3, 0, 2, 1, 0};
  usize expected[] = {3, 2, 1, 0, 0, 0};

  move_zeros(a, 6);
  move_zeros(a, 6);

  TEST_ASSERT_EQUAL_UINT64_ARRAY(expected, a, 6);
}

int main(void)
{
  UNITY_BEGIN();

  RUN_TEST(test_move_zeros_empty);
  RUN_TEST(test_move_zeros_single_zero);
  RUN_TEST(test_move_zeros_single_nonzero);
  RUN_TEST(test_move_zeros_all_zeros);
  RUN_TEST(test_move_zeros_no_zeros);
  RUN_TEST(test_move_zeros_leading_zeros);
  RUN_TEST(test_move_zeros_trailing_zeros);
  RUN_TEST(test_move_zeros_alternating);
  RUN_TEST(test_move_zeros_consecutive_zeros);
  RUN_TEST(test_move_zeros_duplicate_nonzeros);
  RUN_TEST(test_move_zeros_preserve_order);
  RUN_TEST(test_move_zeros_single_nonzero_among_zeros);
  RUN_TEST(test_move_zeros_unsigned_limits);
  RUN_TEST(test_move_zeros_partial_sequence);
  RUN_TEST(test_move_zeros_subarray);
  RUN_TEST(test_move_zeros_idempotence);

  return UNITY_END();
}
