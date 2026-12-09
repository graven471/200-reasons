#include "004-is-sorted/solution.h"
#include "unity_internals.h"
#include "unity.h"
#include "common.h"
#include "unity.h"

void setUp(void) {}
void tearDown(void) {}

void test_is_sorted_empty(void)
{
  const usize a[] = {42};

  TEST_ASSERT_TRUE(is_sorted(a, 0));
}

void test_is_sorted_single_element(void)
{
  const usize a[] = {42};

  TEST_ASSERT_TRUE(is_sorted(a, 1));
}

void test_is_sorted_two_ascending(void)
{
  const usize a[] = {1, 2};

  TEST_ASSERT_TRUE(is_sorted(a, 2));
}

void test_is_sorted_two_descending(void)
{
  const usize a[] = {2, 1};

  TEST_ASSERT_FALSE(is_sorted(a, 2));
}

void test_is_sorted_two_equal(void)
{
  const usize a[] = {7, 7};

  TEST_ASSERT_TRUE(is_sorted(a, 2));
}

void test_is_sorted_ascending(void)
{
  const usize a[] = {1, 2, 3, 4, 5};

  TEST_ASSERT_TRUE(is_sorted(a, 5));
}

void test_is_sorted_descending(void)
{
  const usize a[] = {5, 4, 3, 2, 1};

  TEST_ASSERT_FALSE(is_sorted(a, 5));
}

void test_is_sorted_nonconsecutive(void)
{
  const usize a[] = {1, 5, 19, 42, 100};

  TEST_ASSERT_TRUE(is_sorted(a, 5));
}

void test_is_sorted_duplicates(void)
{
  const usize a[] = {1, 2, 2, 3, 3, 5};

  TEST_ASSERT_TRUE(is_sorted(a, 6));
}

void test_is_sorted_all_equal(void)
{
  const usize a[] = {7, 7, 7, 7, 7};

  TEST_ASSERT_TRUE(is_sorted(a, 5));
}

void test_is_sorted_violation_at_beginning(void)
{
  const usize a[] = {2, 1, 3, 4, 5};

  TEST_ASSERT_FALSE(is_sorted(a, 5));
}

void test_is_sorted_violation_at_middle(void)
{
  const usize a[] = {1, 2, 4, 3, 5};

  TEST_ASSERT_FALSE(is_sorted(a, 5));
}

void test_is_sorted_violation_at_end(void)
{
  const usize a[] = {1, 2, 3, 5, 4};

  TEST_ASSERT_FALSE(is_sorted(a, 5));
}

void test_is_sorted_violation_after_duplicates(void)
{
  const usize a[] = {1, 2, 2, 2, 1};

  TEST_ASSERT_FALSE(is_sorted(a, 5));
}

void test_is_sorted_all_zeros(void)
{
  const usize a[] = {0, 0, 0, 0};

  TEST_ASSERT_TRUE(is_sorted(a, 4));
}

void test_is_sorted_unsigned_limits(void)
{
  const usize a[] = {0, 1, SIZE_MAX - 1, SIZE_MAX};

  TEST_ASSERT_TRUE(is_sorted(a, 4));
}

void test_is_sorted_unsigned_wraparound(void)
{
  const usize a[] = {SIZE_MAX, 0};

  TEST_ASSERT_FALSE(is_sorted(a, 2));
}

void test_is_sorted_partial_sequence(void)
{
  const usize a[] = {1, 2, 3, 4, 0};

  TEST_ASSERT_TRUE(is_sorted(a, 4));
  TEST_ASSERT_FALSE(is_sorted(a, 5));
}

void test_is_sorted_subarray(void)
{
  const usize a[] = {99, 1, 2, 3, 4, 0};

  TEST_ASSERT_TRUE(is_sorted(a + 1, 4));
}

void test_is_sorted_input_unchanged(void)
{
  usize       a[]        = {1, 5, 3, 2, 4};
  const usize expected[] = {1, 5, 3, 2, 4};

  TEST_ASSERT_FALSE(is_sorted(a, 5));
  TEST_ASSERT_EQUAL_UINT64_ARRAY(expected, a, 5);
}

int main(void)
{
  UNITY_BEGIN();

  RUN_TEST(test_is_sorted_empty);
  RUN_TEST(test_is_sorted_single_element);
  RUN_TEST(test_is_sorted_two_ascending);
  RUN_TEST(test_is_sorted_two_descending);
  RUN_TEST(test_is_sorted_two_equal);
  RUN_TEST(test_is_sorted_ascending);
  RUN_TEST(test_is_sorted_descending);
  RUN_TEST(test_is_sorted_nonconsecutive);
  RUN_TEST(test_is_sorted_duplicates);
  RUN_TEST(test_is_sorted_all_equal);
  RUN_TEST(test_is_sorted_violation_at_beginning);
  RUN_TEST(test_is_sorted_violation_at_middle);
  RUN_TEST(test_is_sorted_violation_at_end);
  RUN_TEST(test_is_sorted_violation_after_duplicates);
  RUN_TEST(test_is_sorted_all_zeros);
  RUN_TEST(test_is_sorted_unsigned_limits);
  RUN_TEST(test_is_sorted_unsigned_wraparound);
  RUN_TEST(test_is_sorted_partial_sequence);
  RUN_TEST(test_is_sorted_subarray);
  RUN_TEST(test_is_sorted_input_unchanged);

  return UNITY_END();
};
