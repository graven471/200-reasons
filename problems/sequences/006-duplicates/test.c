#include "006-duplicates/solution.h"
#include "unity_internals.h"
#include "unity.h"

void setUp(void) {}
void tearDown(void) {}

static void test_empty(void)
{
  usize a[] = {0};

  TEST_ASSERT_EQUAL_UINT64(0, dedup_sorted(a, 0));
}

static void test_single_element(void)
{
  usize a[] = {42};

  TEST_ASSERT_EQUAL_UINT64(1, dedup_sorted(a, 1));
  TEST_ASSERT_EQUAL_UINT64(42, a[0]);
}

static void test_no_duplicates(void)
{
  usize a[]        = {1, 2, 3, 4, 5};
  usize expected[] = {1, 2, 3, 4, 5};

  usize k = dedup_sorted(a, 5);

  TEST_ASSERT_EQUAL_UINT64(5, k);
  TEST_ASSERT_EQUAL_MEMORY(expected, a, k * sizeof(usize));
}

static void test_all_duplicates(void)
{
  usize a[] = {7, 7, 7, 7, 7};

  usize k = dedup_sorted(a, 5);

  TEST_ASSERT_EQUAL_UINT64(1, k);
  TEST_ASSERT_EQUAL_UINT64(7, a[0]);
}

static void test_duplicates_at_beginning(void)
{
  usize a[]        = {1, 1, 1, 2, 3};
  usize expected[] = {1, 2, 3};

  usize k = dedup_sorted(a, 5);

  TEST_ASSERT_EQUAL_UINT64(3, k);
  TEST_ASSERT_EQUAL_MEMORY(expected, a, k * sizeof(usize));
}

static void test_duplicates_at_middle(void)
{
  usize a[]        = {1, 2, 2, 2, 3, 4, 5};
  usize expected[] = {1, 2, 3, 4, 5};

  usize k = dedup_sorted(a, 7);

  TEST_ASSERT_EQUAL_UINT64(5, k);
  TEST_ASSERT_EQUAL_MEMORY(expected, a, k * sizeof(usize));
}

static void test_duplicates_at_end(void)
{
  usize a[]        = {1, 2, 3, 3, 3};
  usize expected[] = {1, 2, 3};

  usize k = dedup_sorted(a, 5);

  TEST_ASSERT_EQUAL_UINT64(3, k);
  TEST_ASSERT_EQUAL_MEMORY(expected, a, k * sizeof(usize));
}

static void test_multiple_duplicate_runs(void)
{
  usize a[]        = {1, 1, 2, 3, 3, 4, 4, 5};
  usize expected[] = {1, 2, 3, 4, 5};

  usize k = dedup_sorted(a, 8);

  TEST_ASSERT_EQUAL_UINT64(5, k);
  TEST_ASSERT_EQUAL_MEMORY(expected, a, k * sizeof(usize));
}

static void test_two_equal_elements(void)
{
  usize a[] = {1, 1};

  TEST_ASSERT_EQUAL_UINT64(1, dedup_sorted(a, 2));
  TEST_ASSERT_EQUAL_UINT64(1, a[0]);
}

static void test_two_distinct_elements(void)
{
  usize a[]        = {1, 2};
  usize expected[] = {1, 2};

  usize k = dedup_sorted(a, 2);

  TEST_ASSERT_EQUAL_UINT64(2, k);
  TEST_ASSERT_EQUAL_MEMORY(expected, a, k * sizeof(usize));
}

static void test_unsigned_boundaries(void)
{
  usize max = (usize)-1;

  usize a[]        = {0, 0, 1, max, max};
  usize expected[] = {0, 1, max};

  usize k = dedup_sorted(a, 5);

  TEST_ASSERT_EQUAL_UINT64(3, k);
  TEST_ASSERT_EQUAL_MEMORY(expected, a, k * sizeof(usize));
}

int main(void)
{
  UNITY_BEGIN();

  RUN_TEST(test_empty);
  RUN_TEST(test_single_element);
  RUN_TEST(test_no_duplicates);
  RUN_TEST(test_all_duplicates);
  RUN_TEST(test_duplicates_at_beginning);
  RUN_TEST(test_duplicates_at_middle);
  RUN_TEST(test_duplicates_at_end);
  RUN_TEST(test_multiple_duplicate_runs);
  RUN_TEST(test_two_equal_elements);
  RUN_TEST(test_two_distinct_elements);
  RUN_TEST(test_unsigned_boundaries);

  return UNITY_END();
}
