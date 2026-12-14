#include "unity.h"
#include "solution.h"

void setUp(void) {}
void tearDown(void) {}

void test_missing_empty(void)
{
  usize a[] = {42};

  TEST_ASSERT_EQUAL_UINT64(0, missing_number(a, 0));
}

void test_missing_single_zero(void)
{
  usize a[] = {0};

  TEST_ASSERT_EQUAL_UINT64(1, missing_number(a, 1));
}

void test_missing_single_one(void)
{
  usize a[] = {1};

  TEST_ASSERT_EQUAL_UINT64(0, missing_number(a, 1));
}

void test_missing_first(void)
{
  usize a[] = {1, 2, 3, 4, 5};

  TEST_ASSERT_EQUAL_UINT64(0, missing_number(a, 5));
}

void test_missing_last(void)
{
  usize a[] = {0, 1, 2, 3, 4};

  TEST_ASSERT_EQUAL_UINT64(5, missing_number(a, 5));
}

void test_missing_middle(void)
{
  usize a[] = {0, 1, 3, 4, 5};

  TEST_ASSERT_EQUAL_UINT64(2, missing_number(a, 5));
}

void test_missing_unsorted(void)
{
  usize a[] = {4, 1, 0, 5, 2};

  TEST_ASSERT_EQUAL_UINT64(3, missing_number(a, 5));
}

void test_missing_reverse_sorted(void)
{
  usize a[] = {6, 5, 4, 2, 1, 0};

  TEST_ASSERT_EQUAL_UINT64(3, missing_number(a, 6));
}

void test_missing_one(void)
{
  usize a[] = {4, 3, 0, 5, 2};

  TEST_ASSERT_EQUAL_UINT64(1, missing_number(a, 5));
}

void test_missing_n_minus_one(void)
{
  usize a[] = {0, 1, 2, 3, 5};

  TEST_ASSERT_EQUAL_UINT64(4, missing_number(a, 5));
}

void test_missing_zero_unsorted(void)
{
  usize a[] = {5, 1, 4, 3, 2};

  TEST_ASSERT_EQUAL_UINT64(0, missing_number(a, 5));
}

void test_missing_n_unsorted(void)
{
  usize a[] = {4, 3, 0, 1, 2};

  TEST_ASSERT_EQUAL_UINT64(5, missing_number(a, 5));
}

void test_missing_two_elements_zero(void)
{
  usize a[] = {2, 1};

  TEST_ASSERT_EQUAL_UINT64(0, missing_number(a, 2));
}

void test_missing_two_elements_one(void)
{
  usize a[] = {2, 0};

  TEST_ASSERT_EQUAL_UINT64(1, missing_number(a, 2));
}

void test_missing_two_elements_two(void)
{
  usize a[] = {1, 0};

  TEST_ASSERT_EQUAL_UINT64(2, missing_number(a, 2));
}

void test_missing_preserve_input(void)
{
  usize a[]        = {4, 1, 0, 5, 2};
  usize expected[] = {4, 1, 0, 5, 2};

  TEST_ASSERT_EQUAL_UINT64(3, missing_number(a, 5));
  TEST_ASSERT_EQUAL_UINT64_ARRAY(expected, a, 5);
}

void test_missing_partial_sequence(void)
{
  usize a[] = {4, 1, 0, 2, 99, 42};

  TEST_ASSERT_EQUAL_UINT64(3, missing_number(a, 4));
}

void test_missing_subarray(void)
{
  usize a[] = {99, 4, 1, 0, 2, 42};

  TEST_ASSERT_EQUAL_UINT64(3, missing_number(a + 1, 4));
}

void test_missing_permutation_independence(void)
{
  usize a[] = {0, 1, 3, 4, 5};
  usize b[] = {5, 3, 0, 4, 1};
  usize c[] = {4, 0, 5, 1, 3};

  TEST_ASSERT_EQUAL_UINT64(2, missing_number(a, 5));
  TEST_ASSERT_EQUAL_UINT64(2, missing_number(b, 5));
  TEST_ASSERT_EQUAL_UINT64(2, missing_number(c, 5));
}

void test_missing_exhaustive_positions(void)
{
  enum
  {
    N = 128
  };

  usize a[N];

  for(usize missing = 0; missing <= N; ++missing)
  {
    usize j = 0;

    for(usize value = 0; value <= N; ++value)
    {
      if(value != missing)
        a[j++] = value;
    }

    TEST_ASSERT_EQUAL_UINT64(missing, missing_number(a, N));
  }
}

int main(void)
{
  UNITY_BEGIN();

  RUN_TEST(test_missing_empty);
  RUN_TEST(test_missing_single_zero);
  RUN_TEST(test_missing_single_one);
  RUN_TEST(test_missing_first);
  RUN_TEST(test_missing_last);
  RUN_TEST(test_missing_middle);
  RUN_TEST(test_missing_unsorted);
  RUN_TEST(test_missing_reverse_sorted);
  RUN_TEST(test_missing_one);
  RUN_TEST(test_missing_n_minus_one);
  RUN_TEST(test_missing_zero_unsorted);
  RUN_TEST(test_missing_n_unsorted);
  RUN_TEST(test_missing_two_elements_zero);
  RUN_TEST(test_missing_two_elements_one);
  RUN_TEST(test_missing_two_elements_two);
  RUN_TEST(test_missing_preserve_input);
  RUN_TEST(test_missing_partial_sequence);
  RUN_TEST(test_missing_subarray);
  RUN_TEST(test_missing_permutation_independence);
  RUN_TEST(test_missing_exhaustive_positions);

  return UNITY_END();
}
