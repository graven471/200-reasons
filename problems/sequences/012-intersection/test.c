#include "unity.h"
#include "solution.h"
#include <stdint.h>

void setUp(void) {}
void tearDown(void) {}

void test_intersection_both_empty(void)
{
  usize a[]   = {0};
  usize b[]   = {0};
  usize out[] = {42};

  TEST_ASSERT_EQUAL_UINT64(0, intersection(a, 0, b, 0, out));
  TEST_ASSERT_EQUAL_UINT64(42, out[0]);
}

void test_intersection_first_empty(void)
{
  usize a[]   = {0};
  usize b[]   = {1, 2, 3};
  usize out[] = {42};

  TEST_ASSERT_EQUAL_UINT64(0, intersection(a, 0, b, 3, out));
  TEST_ASSERT_EQUAL_UINT64(42, out[0]);
}

void test_intersection_second_empty(void)
{
  usize a[]   = {1, 2, 3};
  usize b[]   = {0};
  usize out[] = {42};

  TEST_ASSERT_EQUAL_UINT64(0, intersection(a, 3, b, 0, out));
  TEST_ASSERT_EQUAL_UINT64(42, out[0]);
}

void test_intersection_single_match(void)
{
  usize a[] = {5};
  usize b[] = {5};
  usize out[1];

  TEST_ASSERT_EQUAL_UINT64(1, intersection(a, 1, b, 1, out));
  TEST_ASSERT_EQUAL_UINT64(5, out[0]);
}

void test_intersection_single_mismatch(void)
{
  usize a[]   = {5};
  usize b[]   = {7};
  usize out[] = {42};

  TEST_ASSERT_EQUAL_UINT64(0, intersection(a, 1, b, 1, out));
  TEST_ASSERT_EQUAL_UINT64(42, out[0]);
}

void test_intersection_identical(void)
{
  usize a[] = {1, 2, 3, 4, 5};
  usize b[] = {1, 2, 3, 4, 5};
  usize out[5];

  TEST_ASSERT_EQUAL_UINT64(5, intersection(a, 5, b, 5, out));
  TEST_ASSERT_EQUAL_UINT64_ARRAY(a, out, 5);
}

void test_intersection_disjoint_a_smaller(void)
{
  usize a[] = {1, 2, 3};
  usize b[] = {4, 5, 6};
  usize out[3];

  TEST_ASSERT_EQUAL_UINT64(0, intersection(a, 3, b, 3, out));
}

void test_intersection_disjoint_b_smaller(void)
{
  usize a[] = {4, 5, 6};
  usize b[] = {1, 2, 3};
  usize out[3];

  TEST_ASSERT_EQUAL_UINT64(0, intersection(a, 3, b, 3, out));
}

void test_intersection_disjoint_interleaved(void)
{
  usize a[] = {1, 3, 5, 7};
  usize b[] = {2, 4, 6, 8};
  usize out[4];

  TEST_ASSERT_EQUAL_UINT64(0, intersection(a, 4, b, 4, out));
}

void test_intersection_partial_overlap(void)
{
  usize a[]        = {1, 2, 4, 5, 7, 9};
  usize b[]        = {2, 3, 5, 8, 9};
  usize expected[] = {2, 5, 9};
  usize out[5];

  TEST_ASSERT_EQUAL_UINT64(3, intersection(a, 6, b, 5, out));
  TEST_ASSERT_EQUAL_UINT64_ARRAY(expected, out, 3);
}

void test_intersection_first_is_subset(void)
{
  usize a[] = {2, 4, 6};
  usize b[] = {1, 2, 3, 4, 5, 6, 7};
  usize out[3];

  TEST_ASSERT_EQUAL_UINT64(3, intersection(a, 3, b, 7, out));
  TEST_ASSERT_EQUAL_UINT64_ARRAY(a, out, 3);
}

void test_intersection_second_is_subset(void)
{
  usize a[] = {1, 2, 3, 4, 5, 6, 7};
  usize b[] = {2, 4, 6};
  usize out[3];

  TEST_ASSERT_EQUAL_UINT64(3, intersection(a, 7, b, 3, out));
  TEST_ASSERT_EQUAL_UINT64_ARRAY(b, out, 3);
}

void test_intersection_match_at_last_elements(void)
{
  usize a[] = {1, 3, 9};
  usize b[] = {2, 4, 9};
  usize out[3];

  TEST_ASSERT_EQUAL_UINT64(1, intersection(a, 3, b, 3, out));
  TEST_ASSERT_EQUAL_UINT64(9, out[0]);
}

void test_intersection_match_at_first_elements(void)
{
  usize a[] = {1, 3, 5};
  usize b[] = {1, 4, 6};
  usize out[3];

  TEST_ASSERT_EQUAL_UINT64(1, intersection(a, 3, b, 3, out));
  TEST_ASSERT_EQUAL_UINT64(1, out[0]);
}

void test_intersection_duplicates_equal_multiplicity(void)
{
  usize a[]        = {1, 2, 2, 3};
  usize b[]        = {2, 2, 4};
  usize expected[] = {2, 2};
  usize out[3];

  TEST_ASSERT_EQUAL_UINT64(2, intersection(a, 4, b, 3, out));
  TEST_ASSERT_EQUAL_UINT64_ARRAY(expected, out, 2);
}

void test_intersection_duplicates_more_in_a(void)
{
  usize a[]        = {2, 2, 2, 2, 3};
  usize b[]        = {2, 2, 4};
  usize expected[] = {2, 2};
  usize out[3];

  TEST_ASSERT_EQUAL_UINT64(2, intersection(a, 5, b, 3, out));
  TEST_ASSERT_EQUAL_UINT64_ARRAY(expected, out, 2);
}

void test_intersection_duplicates_more_in_b(void)
{
  usize a[]        = {1, 2, 2};
  usize b[]        = {2, 2, 2, 2, 3};
  usize expected[] = {2, 2};
  usize out[3];

  TEST_ASSERT_EQUAL_UINT64(2, intersection(a, 3, b, 5, out));
  TEST_ASSERT_EQUAL_UINT64_ARRAY(expected, out, 2);
}

void test_intersection_multiple_duplicate_groups(void)
{
  usize a[]        = {1, 1, 2, 2, 2, 3, 5, 5};
  usize b[]        = {1, 2, 2, 3, 3, 5, 5, 5};
  usize expected[] = {1, 2, 2, 3, 5, 5};
  usize out[8];

  TEST_ASSERT_EQUAL_UINT64(6, intersection(a, 8, b, 8, out));
  TEST_ASSERT_EQUAL_UINT64_ARRAY(expected, out, 6);
}

void test_intersection_all_equal(void)
{
  usize a[]        = {7, 7, 7, 7, 7};
  usize b[]        = {7, 7, 7};
  usize expected[] = {7, 7, 7};
  usize out[3];

  TEST_ASSERT_EQUAL_UINT64(3, intersection(a, 5, b, 3, out));
  TEST_ASSERT_EQUAL_UINT64_ARRAY(expected, out, 3);
}

void test_intersection_zeros(void)
{
  usize a[]        = {0, 0, 1, 2, 3};
  usize b[]        = {0, 0, 0, 2, 4};
  usize expected[] = {0, 0, 2};
  usize out[5];

  TEST_ASSERT_EQUAL_UINT64(3, intersection(a, 5, b, 5, out));
  TEST_ASSERT_EQUAL_UINT64_ARRAY(expected, out, 3);
}

void test_intersection_unsigned_limits(void)
{
  usize a[]        = {0, 1, SIZE_MAX - 1, SIZE_MAX};
  usize b[]        = {0, 2, SIZE_MAX, SIZE_MAX};
  usize expected[] = {0, SIZE_MAX};
  usize out[4];

  TEST_ASSERT_EQUAL_UINT64(2, intersection(a, 4, b, 4, out));
  TEST_ASSERT_EQUAL_UINT64_ARRAY(expected, out, 2);
}

void test_intersection_preserve_inputs(void)
{
  usize a[] = {1, 2, 2, 3, 5};
  usize b[] = {2, 2, 4, 5};

  usize expected_a[]   = {1, 2, 2, 3, 5};
  usize expected_b[]   = {2, 2, 4, 5};
  usize expected_out[] = {2, 2, 5};
  usize out[4];

  TEST_ASSERT_EQUAL_UINT64(3, intersection(a, 5, b, 4, out));

  TEST_ASSERT_EQUAL_UINT64_ARRAY(expected_a, a, 5);
  TEST_ASSERT_EQUAL_UINT64_ARRAY(expected_b, b, 4);
  TEST_ASSERT_EQUAL_UINT64_ARRAY(expected_out, out, 3);
}

void test_intersection_output_boundaries(void)
{
  usize a[] = {1, 2, 3, 4};
  usize b[] = {2, 4, 5, 6};

  usize out[]      = {99, 42, 42, 42, 42, 99};
  usize expected[] = {99, 2, 4, 42, 42, 99};

  TEST_ASSERT_EQUAL_UINT64(2, intersection(a, 4, b, 4, out + 1));
  TEST_ASSERT_EQUAL_UINT64_ARRAY(expected, out, 6);
}

void test_intersection_partial_sequences(void)
{
  usize a[]        = {1, 2, 3, 4, 5, 6};
  usize b[]        = {2, 3, 4, 5, 6, 7};
  usize expected[] = {2, 3};
  usize out[3];

  TEST_ASSERT_EQUAL_UINT64(2, intersection(a, 3, b, 3, out));
  TEST_ASSERT_EQUAL_UINT64_ARRAY(expected, out, 2);
}

void test_intersection_commutativity(void)
{
  usize a[] = {1, 2, 2, 3, 5};
  usize b[] = {2, 2, 2, 4, 5, 6};

  usize out_ab[5];
  usize out_ba[5];
  usize expected[] = {2, 2, 5};

  usize k1 = intersection(a, 5, b, 6, out_ab);
  usize k2 = intersection(b, 6, a, 5, out_ba);

  TEST_ASSERT_EQUAL_UINT64(3, k1);
  TEST_ASSERT_EQUAL_UINT64(k1, k2);
  TEST_ASSERT_EQUAL_UINT64_ARRAY(expected, out_ab, 3);
  TEST_ASSERT_EQUAL_UINT64_ARRAY(expected, out_ba, 3);
}

void test_intersection_large_sequences(void)
{
  enum
  {
    N = 1024
  };

  usize a[N];
  usize b[N];
  usize out[N];

  for(usize i = 0; i < N; ++i)
  {
    a[i] = i;
    b[i] = i + N / 2;
  }

  usize k = intersection(a, N, b, N, out);

  TEST_ASSERT_EQUAL_UINT64(N / 2, k);

  for(usize i = 0; i < k; ++i)
    TEST_ASSERT_EQUAL_UINT64(i + N / 2, out[i]);
}

int main(void)
{
  UNITY_BEGIN();

  RUN_TEST(test_intersection_both_empty);
  RUN_TEST(test_intersection_first_empty);
  RUN_TEST(test_intersection_second_empty);
  RUN_TEST(test_intersection_single_match);
  RUN_TEST(test_intersection_single_mismatch);
  RUN_TEST(test_intersection_identical);
  RUN_TEST(test_intersection_disjoint_a_smaller);
  RUN_TEST(test_intersection_disjoint_b_smaller);
  RUN_TEST(test_intersection_disjoint_interleaved);
  RUN_TEST(test_intersection_partial_overlap);
  RUN_TEST(test_intersection_first_is_subset);
  RUN_TEST(test_intersection_second_is_subset);
  RUN_TEST(test_intersection_match_at_last_elements);
  RUN_TEST(test_intersection_match_at_first_elements);
  RUN_TEST(test_intersection_duplicates_equal_multiplicity);
  RUN_TEST(test_intersection_duplicates_more_in_a);
  RUN_TEST(test_intersection_duplicates_more_in_b);
  RUN_TEST(test_intersection_multiple_duplicate_groups);
  RUN_TEST(test_intersection_all_equal);
  RUN_TEST(test_intersection_zeros);
  RUN_TEST(test_intersection_unsigned_limits);
  RUN_TEST(test_intersection_preserve_inputs);
  RUN_TEST(test_intersection_output_boundaries);
  RUN_TEST(test_intersection_partial_sequences);
  RUN_TEST(test_intersection_commutativity);
  RUN_TEST(test_intersection_large_sequences);

  return UNITY_END();
}
