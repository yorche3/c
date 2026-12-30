/*
 * Suite de pruebas — distributed_sort (C)
 * Framework: Criterion (runner: make test -> bin/run_tests).
 * Casos: 14 filas de la tabla de 09_Distributed_Sort.md.
 * Adaptaciones:
 *   - La secuencia es IntSequence {int *data; size_t length} del contrato.
 *   - Entrada ausente = puntero IntSequence NULL; indicador de fallo = NULL
 *     (distinto de una secuencia vacía no NULL con length 0).
 *   - La ordenación es in-place: cada caso copia el fixture y se verifica
 *     que se devuelve la misma secuencia ordenada.
 */

#include <criterion/criterion.h>
#include <stddef.h>
#include <string.h>
#include "../include/distributed_sort.h"

typedef IntSequence *(*SortFn)(IntSequence *);

#define LEN(a) (sizeof(a) / sizeof((a)[0]))

static void check_sort(SortFn sort, const char *name, const int *input,
                       const int *expected, size_t length) {
    int work[16] = {0};
    if (length > 0) {
        memcpy(work, input, length * sizeof(int));
    }
    IntSequence seq = {work, length};
    IntSequence *result = sort(&seq);
    cr_assert_eq(result, &seq, "%s should return the same sequence sorted in place", name);
    cr_assert_eq(seq.length, length, "%s should preserve the length", name);
    for (size_t i = 0; i < length; i++) {
        cr_expect_eq(work[i], expected[i],
                     "%s should place %d at index %zu, got %d", name, expected[i], i, work[i]);
    }
}

#define CHECK(fn, in, out) check_sort(fn, #fn, in, out, LEN(in))

static const int counting_input[] = {4, 2, 2, 8, 3, 3, 1};
static const int counting_output[] = {1, 2, 2, 3, 3, 4, 8};
static const int radix_input[] = {170, 45, 75, 90, 802, 24, 2, 66};
static const int radix_output[] = {2, 24, 45, 66, 75, 90, 170, 802};
static const int shell_input[] = {12, 34, 54, 2, 3};
static const int shell_output[] = {2, 3, 12, 34, 54};
static const int zeros_input[] = {0, 0, 1, 0};
static const int zeros_output[] = {0, 0, 0, 1};
static const int bucket_input[] = {8, 2, 4, 1};
static const int bucket_output[] = {1, 2, 4, 8};
static const int equal_input[] = {5, 5, 5, 5};
static const int equal_output[] = {5, 5, 5, 5};
static const int sparse_input[] = {2, 1, 0, 16};
static const int sparse_output[] = {0, 1, 2, 16};
static const int dup_input[] = {1000, 0, 10, 1000};
static const int dup_output[] = {0, 10, 1000, 1000};
static const int tens_input[] = {21, 12, 11};
static const int tens_output[] = {11, 12, 21};
static const int two_zeros_input[] = {0, 0};
static const int two_zeros_output[] = {0, 0};
static const int gaps_input[] = {4, 0, 5, 1, 6, 2, 7, 3};
static const int gaps_output[] = {0, 1, 2, 3, 4, 5, 6, 7};
static const int single_input[] = {5};
static const int single_output[] = {5};
static const int mixed_input[] = {3, 0, 3, 1};
static const int mixed_output[] = {0, 1, 3, 3};
static const int none[] = {0};

static const struct { SortFn fn; const char *name; } all_sorts[] = {
    {counting_sort, "counting_sort"},
    {radix_sort, "radix_sort"},
    {bucket_sort, "bucket_sort"},
    {shell_sort, "shell_sort"},
};

Test(counting_sort, should_sort_spec_cases) {
    CHECK(counting_sort, counting_input, counting_output);
    CHECK(counting_sort, zeros_input, zeros_output);
}

Test(counting_sort, should_handle_common_cases) {
    CHECK(counting_sort, mixed_input, mixed_output);
    check_sort(counting_sort, "counting_sort", none, none, 0);
    check_sort(counting_sort, "counting_sort", single_input, single_output, 1);
    cr_expect_null(counting_sort(NULL));
}

Test(radix_sort, should_sort_spec_cases) {
    CHECK(radix_sort, radix_input, radix_output);
    CHECK(radix_sort, tens_input, tens_output);
    CHECK(radix_sort, two_zeros_input, two_zeros_output);
}

Test(bucket_sort, should_sort_spec_cases) {
    CHECK(bucket_sort, bucket_input, bucket_output);
    CHECK(bucket_sort, equal_input, equal_output);
    CHECK(bucket_sort, sparse_input, sparse_output);
}

Test(bucket_sort, should_handle_common_cases) {
    CHECK(bucket_sort, mixed_input, mixed_output);
    CHECK(bucket_sort, two_zeros_input, two_zeros_output);
    check_sort(bucket_sort, "bucket_sort", none, none, 0);
    check_sort(bucket_sort, "bucket_sort", single_input, single_output, 1);
    cr_expect_null(bucket_sort(NULL));
}

Test(bucket_sort_radix_sort, should_sort_shared_duplicate_case) {
    CHECK(bucket_sort, dup_input, dup_output);
    CHECK(radix_sort, dup_input, dup_output);
}

Test(shell_sort, should_sort_spec_cases) {
    CHECK(shell_sort, shell_input, shell_output);
    CHECK(shell_sort, gaps_input, gaps_output);
}

Test(all_sorts, should_handle_empty_and_single_element) {
    for (size_t i = 0; i < LEN(all_sorts); i++) {
        check_sort(all_sorts[i].fn, all_sorts[i].name, none, none, 0);
        check_sort(all_sorts[i].fn, all_sorts[i].name, single_input, single_output, 1);
    }
}

Test(all_sorts, should_sort_mixed_duplicates) {
    for (size_t i = 0; i < LEN(all_sorts); i++) {
        check_sort(all_sorts[i].fn, all_sorts[i].name, mixed_input, mixed_output, LEN(mixed_input));
    }
}

Test(all_sorts, should_return_failure_indicator_for_absent_input) {
    for (size_t i = 0; i < LEN(all_sorts); i++) {
        cr_expect_eq(all_sorts[i].fn(NULL), NULL,
                     "%s should return NULL for absent input", all_sorts[i].name);
    }
}
