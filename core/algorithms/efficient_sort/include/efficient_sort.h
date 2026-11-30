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
 * Test surface: the heap helpers mutate arr in place and return arr.
 * sift_down requires n <= arr->length and root < n: a NULL arr, n == 0,
 * n > arr->length or root >= n returns NULL without mutating the array.
 * heap_build accepts any present sequence and is a no-op for length <= 1.
 */
IntSequence *heap_build(IntSequence *arr);
IntSequence *sift_down(IntSequence *arr, size_t n, size_t root);

/*
 * rb_empty creates a present empty tree; rb_insert completes an insertion and
 * blackens the root. Both return NULL on failure: an allocation failure leaves
 * the tree unmodified. rb_to_sequence returns a new caller-owned sequence and
 * yields a present empty sequence (length 0, values NULL) for a present empty
 * tree. rb_free releases the tree and its nodes; NULL is a no-op.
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
