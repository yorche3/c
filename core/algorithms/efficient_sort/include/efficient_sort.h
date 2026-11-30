#ifndef EfficientSort_H
#define EfficientSort_H

#include <stdbool.h>
#include <stddef.h>

typedef struct {
    int *values;
    size_t length;
} IntSequence;

typedef struct RedBlackNode RedBlackNode;
typedef struct RedBlackTree RedBlackTree;

/*
 * NULL denotes an absent sequence. A present empty sequence has length zero
 * and may have NULL values; otherwise values points to length integers.
 * Quick and heap return the input; merge and tree sort return a new sequence
 * whose container and values are owned by the caller and freed with free().
 */
IntSequence *quick_sort(IntSequence *arr);
IntSequence *merge_sort(const IntSequence *arr);
IntSequence *heap_sort(IntSequence *arr);
IntSequence *red_black_tree_sort(const IntSequence *arr);

/*
 * Test surface: heap helpers mutate and return arr, or NULL for invalid input.
 * sift_down requires n <= arr->length and root < n.
 */
IntSequence *heap_build(IntSequence *arr);
IntSequence *sift_down(IntSequence *arr, size_t n, size_t root);

/*
 * rb_empty creates a present empty tree; rb_insert completes an insertion.
 * Both return NULL on failure. rb_to_sequence returns a new caller-owned
 * sequence. rb_free releases the tree and its nodes.
 * Inspector node arguments must be non-NULL; NULL denotes a missing child.
 */
RedBlackTree *rb_empty(void);
RedBlackTree *rb_insert(RedBlackTree *tree, int value);
IntSequence *rb_to_sequence(const RedBlackTree *tree);
void rb_free(RedBlackTree *tree);
const RedBlackNode *rb_root(const RedBlackTree *tree);
int rb_key(const RedBlackNode *node);
size_t rb_count(const RedBlackNode *node);
bool rb_is_red(const RedBlackNode *node);
const RedBlackNode *rb_left(const RedBlackNode *node);
const RedBlackNode *rb_right(const RedBlackNode *node);

#endif
