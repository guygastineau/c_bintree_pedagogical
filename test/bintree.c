#include "vendor/unity.h"
#include "../src/bintree.h"

// The test header
#include "bintree.h"
#include <stdlib.h>

static Tree *tree_from_arr(int n, int arr[n])
{
  Tree *tree = NULL;
  for (int i=0; i < n; i++) {
    tree_insert(&tree, arr[i]);
  }
  return tree;
}

static int compare_ints(const void *px, const void *py)
{
  int x = *(const int *)px;
  int y = *(const int *)py;
  return x - y;
}

static Tree *tree = NULL;

void setUp(void) {}

void tearDown(void)
{
  tree_destroy(tree);
  tree = NULL;
}

static void test_singleton_and_destroy(void)
{
  tree = tree_singleton(1);
  TEST_ASSERT_NOT_NULL_MESSAGE(tree, "singleton tree should not be NULL!");
}

static void test_size_1(void)
{
  tree = tree_singleton(1);
  TEST_ASSERT_NOT_NULL_MESSAGE(tree, "singleton tree should not be NULL!");
  TEST_ASSERT_EQUAL_MESSAGE(1, tree_size(tree), "Singleton tree has size other than 1!");
}

static void test_insert_and_size(void)
{
  tree = tree_singleton(1);
  TEST_ASSERT_NOT_NULL_MESSAGE(tree, "singleton tree should not be NULL!");
  TEST_ASSERT_EQUAL_MESSAGE(0, tree_insert(&tree, 2), "Tree insert failed unexpectedly!");
  TEST_ASSERT_EQUAL_MESSAGE(2, tree_size(tree), "Expected tree of size 2!");
}

static void test_insert_and_member(void)
{
  int arr[] = {3, 5, 2, 4, 1};
  int n = sizeof(arr)/sizeof(*arr);
  tree = tree_from_arr(n, arr);
  TEST_ASSERT_NOT_NULL_MESSAGE(tree, "singleton tree should not be NULL!");
  for (int i=0; i < n; i++) {
    TEST_ASSERT_TRUE_MESSAGE(tree_member(tree, arr[i]), "Value from array not found in tree!");
  }
}

static void test_height(void)
{
  int arr[] = {3, 5, 2, 4, 1};
  int n = sizeof(arr)/sizeof(*arr);
  tree = tree_from_arr(n, arr);
  TEST_ASSERT_NOT_NULL_MESSAGE(tree, "singleton tree should not be NULL!");
  TEST_ASSERT_EQUAL_MESSAGE(3, tree_height(tree), "Expected tree height to be 3!");
}

static void test_delete(void)
{
  int arr[] = {12, 4, 5, 16, 14, 17, 15, 9, 8, 7};
  int n = sizeof(arr)/sizeof(*arr);
  tree = tree_from_arr(n, arr);
  TEST_ASSERT_NOT_NULL_MESSAGE(tree, "singelton tree should not be NULL!");
  // Double and triple insert some element from arr, to test that `tree_delete' handles duplicates.
  for (int i=n/3; i < n; i++) {
    tree_insert(&tree, arr[i]);
  }
  for (int i=2*n/3; i < n; i++) {
    tree_insert(&tree, arr[i]);
  }
  for (int i=0; i < n; i++) {
    TEST_ASSERT_TRUE_MESSAGE(tree_member(tree, arr[i]), "Value from array not found in tree!");
    tree_delete(&tree, arr[i]);
    TEST_ASSERT_FALSE_MESSAGE(tree_member(tree, arr[i]), "Value should no longer be a member of tree!");
  }
  TEST_ASSERT_NULL_MESSAGE(tree, "tree should be NULL after deleting all elements!");
}

static void test_ascending_order_array(void)
{
  int arr[] = {3, 5, 2, 4, 1, 10, 7, 8, 9, 6};
  int n = sizeof(arr)/sizeof(*arr);
  tree = tree_from_arr(n, arr);
  TEST_ASSERT_NOT_NULL_MESSAGE(tree, "singleton tree should not be NULL!");
  // Sort our input array.
  qsort(arr, n, sizeof(int), compare_ints);
  int ascending_actual[sizeof(arr)/sizeof(*arr)] = {0};
  TEST_ASSERT_EQUAL_MESSAGE(n, tree_asc_array(tree, n, ascending_actual), "tree_asc_array didn't write the expected number of elements!");
  TEST_ASSERT_EQUAL_INT_ARRAY_MESSAGE(arr, ascending_actual, n, "Ascending array from tree is incorrect!");
}

int run_bintree_suite(void)
{
   UnityBegin("bintree suite");

   RUN_TEST(test_singleton_and_destroy);
   RUN_TEST(test_size_1);
   RUN_TEST(test_insert_and_size);
   RUN_TEST(test_insert_and_member);
   RUN_TEST(test_height);
   RUN_TEST(test_delete);
   RUN_TEST(test_ascending_order_array);

   return UnityEnd();
}
