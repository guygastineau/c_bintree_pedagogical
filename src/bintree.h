#ifndef BINTREE_H
#define BINTREE_H

#include <stdbool.h>

typedef struct Tree Tree;

// Creates a new Tree holding only the value `x'.
Tree *tree_singleton(int x);
// Inserts a new value into `tree' following the rules of a binary tree
// that is, left children are less than and right children are greater than.
// Trees should return `0' on sucess and any other number on failure.
// Repeats of a value are allowed, but they should be passed to the left child of the matching node.
int tree_insert(Tree **tree, int x);
// Delete all nodes carrying data equivalent to `x'.
int tree_delete(Tree **tree, int x);
// Check whether a value is present in `tree'.
bool tree_member(Tree *tree, int x);
// The number of elements in `tree'.
int tree_size(Tree *tree);
// The height of the tallest branch in `tree'.
int tree_height(Tree *tree);
// Returns how many elements were written to `arr', or a negative number
// indicates the output array was smaller than the total elements of `tree'.
// In this case, the absolute value of the return value is the number of elements
// remaining unwritten to the buffer.
int tree_asc_array(Tree *tree, int n, int arr[n]);
// Destroy the entire `tree' (free all of the memory correctly).
void tree_destroy(Tree *tree);

#endif // BINTREE_H
