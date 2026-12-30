#ifndef DISTRIBUTED_SORT_H
#define DISTRIBUTED_SORT_H

#include <stddef.h>

typedef struct {
    int *data;
    size_t length;
} IntSequence;

/*
 * The caller owns the sequence and its mutable data. A non-NULL sequence
 * with length zero is empty; otherwise data points to length non-negative
 * integers. On success, each operation returns the sequence sorted in place;
 * NULL denotes failure.
 */
IntSequence *counting_sort(IntSequence *arr);
IntSequence *radix_sort(IntSequence *arr);
IntSequence *bucket_sort(IntSequence *arr);
IntSequence *shell_sort(IntSequence *arr);

#endif
