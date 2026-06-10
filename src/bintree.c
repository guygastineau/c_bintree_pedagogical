#include "bintree.h"

#include <stdlib.h>

struct Tree {
  int x;
  Tree *left;
  Tree *right;
};

Tree *tree_singleton(int x)
{
  Tree *tree = malloc(sizeof(struct Tree));
  if (!tree) {
    return NULL;
  }
  tree->x = x;
  tree->left = NULL;
  tree->right = NULL;
  return tree;
}

// Invariant assume tree is not NULL.
static void insert_subtree(Tree **tree, Tree *subtree)
{
  if (*tree == NULL) {
    *tree = subtree;
    return;
  }
  if (subtree == NULL) {
    return;
  }
  if ((*tree)->x - subtree->x < 0) {
    // subtree root is greater.
    insert_subtree(&(*tree)->right, subtree);
  } else {
    // subtree root is lesser or equal.
    insert_subtree(&(*tree)->left, subtree);
  }
}

int tree_insert(Tree **tree, int x)
{
  if (!tree) {
    return -1;
  }
  Tree *subtree = tree_singleton(x);
  if (!subtree) {
    return -1;
  }
  insert_subtree(tree, subtree);
  return 0;
}

int tree_delete(Tree **tree, int x)
{
  if (!tree) {
    return -1;
  }
  if (*tree == NULL) {
    return 0;
  }
  int cmp = (*tree)->x - x;
  if (cmp == 0) {
    // x is equal.
    // We favor the left side, but it shouldn't really matter.
    Tree *to_delete = *tree;
    *tree = to_delete->left;

    insert_subtree(tree, to_delete->right);
    free(to_delete);
    // Handle case of multiple entries.
    return tree_delete(tree, x);
  } else if (cmp < 0) {
    // x is greater
    return tree_delete(&(*tree)->right, x);
  } else {
    // x is lesser
    return tree_delete(&(*tree)->left, x);
  }
}

bool tree_member(Tree *tree, int x)
{
  if (!tree) {
    return false;
  }
  int cmp = tree->x - x;
  if (cmp == 0) {
    return true;
  } else if (cmp < 0) {
    return tree_member(tree->right, x);
  } else {
    return tree_member(tree->left, x);
  }
}

int tree_size(Tree *tree)
{
  if (!tree) {
    return 0;
  }
  return 1 + tree_size(tree->left) + tree_size(tree->right);
}

int tree_height(Tree *tree)
{
  if (!tree) {
    return 0;
  }
  int left_height = tree_height(tree->left);
  int right_height = tree_height(tree->right);
  return 1 + ((left_height > right_height) ? left_height : right_height);
}

int tree_asc_array(Tree *tree, int n, int arr[n])
{
  if (!tree || n == 0) {
    return 0;
  }
  int written = tree_asc_array(tree->left, n, arr);
  if (written < n) {
    arr[written++] = tree->x;
    written += tree_asc_array(tree->right, n - written, (written < n) ? &arr[written] : NULL);
  }
  return written;
}

void tree_destroy(Tree *tree)
{
  if (!tree) {
    return;
  }
  tree_destroy(tree->left);
  tree_destroy(tree->right);
  free(tree);
}
