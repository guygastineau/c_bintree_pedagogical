#include "bintree.h"

#include <stdlib.h>

struct Tree {
  // Tree fields here.
  // Dummy field.
  int what_is_this;
};


Tree *tree_singleton(int x)
{
  (void)x;
  return NULL;
}

int tree_insert(Tree **tree, int x)
{
  (void)tree;
  (void)x;
  return -1;
}

int tree_delete(Tree **tree, int x)
{
  (void)tree;
  (void)x;
  return -1;
}

bool tree_member(Tree *tree, int x)
{
  (void)tree;
  (void)x;
  return false;
}

int tree_size(Tree *tree)
{
  (void)tree;
  return -1;
}

int tree_height(Tree *tree)
{
  (void)tree;
  return -1;
}

int tree_asc_array(Tree *tree, int n, int arr[n])
{
  (void)tree;
  (void)n;
  (void)arr;
  return 0;
}

void tree_destroy(Tree *tree)
{
  (void)tree;
}
