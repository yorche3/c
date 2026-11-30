/*
 * Suite de pruebas — efficient_sort (C)
 * Framework: Criterion (ParameterizedTest: una fila de la especificación por caso).
 * Indicador de ausencia: NULL (IntSequence *); la secuencia vacía presente es
 * un IntSequence con length 0 y values NULL.
 * Adaptaciones de tipo:
 *   - Las secuencias son IntSequence {int *values; size_t length}, construidas
 *     en cada caso a partir de un fixture constante (aislamiento por copia).
 *   - Las filas con varias entradas (impar/par, dos elementos, un solo
 *     elemento y vacía) ejecutan cada parte dentro del mismo caso.
 *   - El árbol se inspecciona con rb_root/rb_key/rb_count/rb_is_red/rb_left/rb_right.
 */

#include <criterion/criterion.h>
#include <criterion/parameterized.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>
#include "../include/efficient_sort.h"

#define MAX_PARTS 3
#define MAX_LEN 8
/* Los parámetros viajan entre procesos: el nombre va en línea, sin punteros. */
#define NAME_LEN 48

typedef struct {
    int input[MAX_LEN];
    int expected[MAX_LEN];
    size_t length;
} SortPart;

typedef struct {
    char name[NAME_LEN];
    size_t part_count;
    SortPart parts[MAX_PARTS];
} SortCase;

static const SortCase sort_cases[] = {
    {"unordered sequence", 1,
     {{{12, 11, 13, 5, 6, 7}, {5, 6, 7, 11, 12, 13}, 6}}},
    {"sequence with duplicates", 1,
     {{{4, 10, 3, 5, 1, 4}, {1, 3, 4, 4, 5, 10}, 6}}},
    {"all equal", 1, {{{5, 5, 5}, {5, 5, 5}, 3}}},
    {"ascending", 1, {{{1, 2, 3, 4, 5}, {1, 2, 3, 4, 5}, 5}}},
    {"reverse-ordered sequence", 1,
     {{{9, 8, 7, 6, 5, 4}, {4, 5, 6, 7, 8, 9}, 6}}},
    {"odd and even sized sequences", 2,
     {{{3, 1, 2}, {1, 2, 3}, 3}, {{4, 2, 1, 3}, {1, 2, 3, 4}, 4}}},
    {"sequence with negatives", 1,
     {{{0, -5, 7, -2, 3}, {-5, -2, 0, 3, 7}, 5}}},
    {"two elements", 3,
     {{{2, 1}, {1, 2}, 2}, {{1, 2}, {1, 2}, 2}, {{1, 1}, {1, 1}, 2}}},
    {"repeated negatives", 1, {{{-1, 0, -1}, {-1, -1, 0}, 3}}},
    {"single element and empty", 2,
     {{{1}, {1}, 1}, {{0}, {0}, 0}}},
};

typedef IntSequence *(*MutableSort)(IntSequence *);
typedef IntSequence *(*CopyingSort)(const IntSequence *);

static IntSequence make_sequence(const int *source, size_t length, int *storage) {
    IntSequence sequence = {NULL, length};
    if (length > 0) {
        memcpy(storage, source, length * sizeof *storage);
        sequence.values = storage;
    }
    return sequence;
}

static void expect_sorted_permutation(const IntSequence *actual, const SortPart *part,
                                      const char *algorithm, const char *name) {
    size_t i;
    size_t j;
    cr_assert_not_null(actual, "%s should return a present sequence for case '%s'",
                       algorithm, name);
    cr_assert_eq(actual->length, part->length,
                 "%s should keep the length for case '%s'", algorithm, name);
    for (i = 1; i < actual->length; i++) {
        cr_expect_leq(actual->values[i - 1], actual->values[i],
                      "%s should order position %zu for case '%s'", algorithm, i, name);
    }
    for (i = 0; i < part->length; i++) {
        size_t wanted = 0;
        size_t found = 0;
        for (j = 0; j < part->length; j++) {
            wanted += (size_t)(part->input[j] == part->input[i]);
            found += (size_t)(actual->values[j] == part->input[i]);
        }
        cr_expect_eq(found, wanted,
                     "%s should preserve the frequency of %d for case '%s'",
                     algorithm, part->input[i], name);
    }
    for (i = 0; i < part->length; i++) {
        cr_expect_eq(actual->values[i], part->expected[i],
                     "%s should output the expected value at %zu for case '%s'",
                     algorithm, i, name);
    }
}

static void run_mutable_case(MutableSort sort, const char *algorithm, const SortCase *c) {
    size_t p;
    for (p = 0; p < c->part_count; p++) {
        int storage[MAX_LEN];
        IntSequence input = make_sequence(c->parts[p].input, c->parts[p].length, storage);
        int *values_before = input.values;
        IntSequence *result = sort(&input);
        cr_expect_eq(result, &input,
                     "%s should return the same container for case '%s'", algorithm, c->name);
        cr_expect_eq(input.values, values_before,
                     "%s should keep the same storage for case '%s'", algorithm, c->name);
        expect_sorted_permutation(&input, &c->parts[p], algorithm, c->name);
    }
}

static void run_copying_case(CopyingSort sort, const char *algorithm, const SortCase *c) {
    size_t p;
    for (p = 0; p < c->part_count; p++) {
        int storage[MAX_LEN];
        IntSequence input = make_sequence(c->parts[p].input, c->parts[p].length, storage);
        IntSequence *result = sort(&input);
        size_t i;
        cr_assert_not_null(result, "%s should return a present sequence for case '%s'",
                           algorithm, c->name);
        cr_expect_neq(result, &input,
                      "%s should return a different container for case '%s'",
                      algorithm, c->name);
        if (c->parts[p].length > 0) {
            cr_expect_neq(result->values, input.values,
                          "%s should return different storage for case '%s'",
                          algorithm, c->name);
        }
        for (i = 0; i < c->parts[p].length; i++) {
            cr_expect_eq(input.values[i], c->parts[p].input[i],
                         "%s should not alter input position %zu for case '%s'",
                         algorithm, i, c->name);
        }
        expect_sorted_permutation(result, &c->parts[p], algorithm, c->name);
        free(result->values);
        free(result);
    }
}

/* Criterion libera el arreglo de parámetros: debe reservarse con cr_malloc. */
#define CASE_PARAMS(group, test_name, Type, table)                                 \
    ParameterizedTestParameters(group, test_name) {                                \
        size_t count = sizeof(table) / sizeof((table)[0]);                         \
        Type *copy = cr_malloc(sizeof(table));                                     \
        memcpy(copy, (table), sizeof(table));                                      \
        return cr_make_param_array(Type, copy, count);                             \
    }

#define SORT_PARAMS(group, test_name) CASE_PARAMS(group, test_name, SortCase, sort_cases)

SORT_PARAMS(efficient_sort_quick, case_is_sorted)
ParameterizedTest(SortCase *c, efficient_sort_quick, case_is_sorted) {
    run_mutable_case(quick_sort, "quick_sort", c);
}

SORT_PARAMS(efficient_sort_heap, case_is_sorted)
ParameterizedTest(SortCase *c, efficient_sort_heap, case_is_sorted) {
    run_mutable_case(heap_sort, "heap_sort", c);
}

SORT_PARAMS(efficient_sort_merge, case_is_sorted)
ParameterizedTest(SortCase *c, efficient_sort_merge, case_is_sorted) {
    run_copying_case(merge_sort, "merge_sort", c);
}

SORT_PARAMS(efficient_sort_red_black, case_is_sorted)
ParameterizedTest(SortCase *c, efficient_sort_red_black, case_is_sorted) {
    run_copying_case(red_black_tree_sort, "red_black_tree_sort", c);
}

/* =========================================================================
 * Entrada ausente — separada de [], [0] y [-1] presentes
 * ========================================================================= */

static void expect_absent_distinct(MutableSort mutable_sort, CopyingSort copying_sort,
                                   const char *algorithm) {
    static const int present_values[][1] = {{0}, {-1}};
    size_t i;
    IntSequence empty = {NULL, 0};
    IntSequence *result;

    if (mutable_sort != NULL) {
        cr_expect_null(mutable_sort(NULL), "%s should return absent for absent input", algorithm);
        result = mutable_sort(&empty);
        cr_expect_eq(result, &empty,
                     "%s should return the same container for present []", algorithm);
    } else {
        cr_expect_null(copying_sort(NULL), "%s should return absent for absent input", algorithm);
        result = copying_sort(&empty);
        cr_expect_neq(result, &empty,
                      "%s should return a new container for present []", algorithm);
    }
    cr_expect_not_null(result, "%s should return present empty for present []", algorithm);
    if (result != NULL) {
        cr_expect_eq(result->length, 0, "%s should return length 0 for present []", algorithm);
        if (copying_sort != NULL) {
            free(result->values);
            free(result);
        }
    }

    for (i = 0; i < 2; i++) {
        int storage[1];
        IntSequence input = make_sequence(present_values[i], 1, storage);
        result = mutable_sort != NULL ? mutable_sort(&input) : copying_sort(&input);
        cr_expect_not_null(result, "%s should return present for [%d]", algorithm,
                           present_values[i][0]);
        if (result != NULL) {
            cr_expect_eq(result->length, 1, "%s should keep length 1 for [%d]", algorithm,
                         present_values[i][0]);
            cr_expect_eq(result->values[0], present_values[i][0],
                         "%s should keep the value of [%d]", algorithm, present_values[i][0]);
            if (copying_sort != NULL) {
                free(result->values);
                free(result);
            }
        }
    }
}

Test(efficient_sort_absent, quick_sort_should_distinguish_absent_from_present) {
    expect_absent_distinct(quick_sort, NULL, "quick_sort");
}

Test(efficient_sort_absent, merge_sort_should_distinguish_absent_from_present) {
    expect_absent_distinct(NULL, merge_sort, "merge_sort");
}

Test(efficient_sort_absent, heap_sort_should_distinguish_absent_from_present) {
    expect_absent_distinct(heap_sort, NULL, "heap_sort");
}

Test(efficient_sort_absent, red_black_tree_sort_should_distinguish_absent_from_present) {
    expect_absent_distinct(NULL, red_black_tree_sort, "red_black_tree_sort");
}

Test(efficient_sort_absent, heap_helpers_should_return_absent_for_absent_input) {
    cr_expect_null(heap_build(NULL), "heap_build should return absent for absent input");
    cr_expect_null(sift_down(NULL, 0, 0), "sift_down should return absent for absent input");
}

Test(efficient_sort_absent, sift_down_should_reject_invalid_bounds_without_mutation) {
    int storage[3] = {3, 1, 2};
    int snapshot[3];
    IntSequence arr = {storage, 3};
    memcpy(snapshot, storage, sizeof storage);

    cr_expect_null(sift_down(&arr, 4, 0),
                   "sift_down should return absent when n > length");
    cr_expect_null(sift_down(&arr, 3, 3),
                   "sift_down should return absent when root >= n");
    cr_expect_null(sift_down(&arr, 0, 0),
                   "sift_down should return absent when n == 0");
    cr_expect_eq(memcmp(storage, snapshot, sizeof storage), 0,
                 "sift_down should not mutate the array on invalid bounds");
}

Test(efficient_sort_absent, rb_helpers_should_reject_absent_tree) {
    cr_expect_null(rb_insert(NULL, 42), "rb_insert(NULL, x) should return absent");
    cr_expect_null(rb_root(NULL), "rb_root(NULL) should return NIL");
    cr_expect_null(rb_to_sequence(NULL), "rb_to_sequence(NULL) should return absent");
    rb_free(NULL);
}

/* =========================================================================
 * Heap — propiedad tras construir y tras cada extracción
 * ========================================================================= */

typedef struct {
    char name[NAME_LEN];
    int values[MAX_LEN];
    size_t length;
} HeapCase;

static const HeapCase heap_cases[] = {
    {"empty", {0}, 0},
    {"single element", {1}, 1},
    {"even size, unordered", {12, 11, 13, 5, 6, 7}, 6},
    {"odd size, unordered", {3, 1, 2}, 3},
    {"even size, small", {4, 2, 1, 3}, 4},
    {"odd size, negatives", {0, -5, 7, -2, 3}, 5},
    {"even size, duplicates", {4, 10, 3, 5, 1, 4}, 6},
};

static void expect_max_heap(const int *values, size_t n, const char *name, const char *step) {
    size_t i;
    for (i = 0; 2 * i + 1 < n; i++) {
        cr_expect_geq(values[i], values[2 * i + 1],
                      "parent %zu should be >= left child %s for case '%s'", i, step, name);
        if (2 * i + 2 < n) {
            cr_expect_geq(values[i], values[2 * i + 2],
                          "parent %zu should be >= right child %s for case '%s'", i, step, name);
        }
    }
}

CASE_PARAMS(efficient_sort_heap_steps, build_and_extract, HeapCase, heap_cases)

ParameterizedTest(HeapCase *c, efficient_sort_heap_steps, build_and_extract) {
    int storage[MAX_LEN];
    IntSequence arr = make_sequence(c->values, c->length, storage);
    size_t end;
    size_t i;

    cr_assert_eq(heap_build(&arr), &arr, "heap_build should return its input for case '%s'",
                 c->name);
    cr_expect_eq(arr.length, c->length, "heap_build should keep the length for case '%s'",
                 c->name);
    expect_max_heap(arr.values, arr.length, c->name, "after build");

    for (end = arr.length; end > 1; end--) {
        int top = arr.values[0];
        arr.values[0] = arr.values[end - 1];
        arr.values[end - 1] = top;
        cr_assert_eq(sift_down(&arr, end - 1, 0), &arr,
                     "sift_down should return its input for case '%s'", c->name);
        expect_max_heap(arr.values, end - 1, c->name, "after extraction");
        for (i = end - 1; i + 1 < arr.length; i++) {
            cr_expect_leq(arr.values[i], arr.values[i + 1],
                          "suffix should be sorted at %zu after extraction for case '%s'",
                          i, c->name);
        }
        for (i = 0; i < end - 1; i++) {
            cr_expect_leq(arr.values[i], arr.values[end - 1],
                          "prefix value %zu should be <= suffix after extraction for case '%s'",
                          i, c->name);
        }
    }
}

/* =========================================================================
 * Árbol rojo-negro (LLRB) — invariantes tras cada inserción completa
 * ========================================================================= */

typedef struct {
    char name[NAME_LEN];
    int values[MAX_LEN];
    size_t length;
} TreeCase;

static const TreeCase tree_cases[] = {
    {"[1, 2] (left rotation)", {1, 2}, 2},
    {"[3, 2, 1] (right rotation and colors)", {3, 2, 1}, 3},
    {"[3, 1, 2] (combined rotations)", {3, 1, 2}, 3},
    {"[1..7] (propagation)", {1, 2, 3, 4, 5, 6, 7}, 7},
    {"[7..1] (reverse propagation)", {7, 6, 5, 4, 3, 2, 1}, 7},
    {"[2, 2, 1, 3, 2] (counters)", {2, 2, 1, 3, 2}, 5},
};

/* Devuelve la altura negra, o -1 si una invariante falla (con el fallo ya registrado). */
static int check_node(const RedBlackNode *node, long long low, long long high, size_t *total,
                      const char *name, size_t step) {
    const RedBlackNode *left;
    const RedBlackNode *right;
    int left_height;
    int right_height;
    if (node == NULL) {
        return 1;
    }
    cr_expect_gt((long long)rb_key(node), low,
                 "key %d should be above ancestor bound after insertion %zu for case '%s'",
                 rb_key(node), step, name);
    cr_expect_lt((long long)rb_key(node), high,
                 "key %d should be below ancestor bound after insertion %zu for case '%s'",
                 rb_key(node), step, name);
    cr_expect_gt(rb_count(node), 0,
                 "counter of %d should be positive after insertion %zu for case '%s'",
                 rb_key(node), step, name);
    *total += rb_count(node);
    left = rb_left(node);
    right = rb_right(node);
    if (rb_is_red(node)) {
        cr_expect(left == NULL || !rb_is_red(left),
                  "red node %d should not have a red left child after insertion %zu for case '%s'",
                  rb_key(node), step, name);
        cr_expect(right == NULL || !rb_is_red(right),
                  "red node %d should not have a red right child after insertion %zu for case '%s'",
                  rb_key(node), step, name);
    }
    cr_expect(right == NULL || !rb_is_red(right),
              "node %d should not have a red right link after insertion %zu for case '%s'",
              rb_key(node), step, name);
    left_height = check_node(left, low, (long long)rb_key(node), total, name, step);
    right_height = check_node(right, (long long)rb_key(node), high, total, name, step);
    cr_expect_eq(left_height, right_height,
                 "black height at %d should be equal on both sides after insertion %zu for case '%s'",
                 rb_key(node), step, name);
    return left_height + (rb_is_red(node) ? 0 : 1);
}

static void expect_llrb(const RedBlackTree *tree, size_t inserted, const char *name) {
    size_t total = 0;
    const RedBlackNode *root = rb_root(tree);
    cr_assert_not_null(root, "root should exist after insertion %zu for case '%s'", inserted, name);
    cr_expect(!rb_is_red(root), "root should be black after insertion %zu for case '%s'",
              inserted, name);
    check_node(root, (long long)INT_MIN - 1LL, (long long)INT_MAX + 1LL, &total, name,
               inserted);
    cr_expect_eq(total, inserted,
                 "counters should sum to %zu insertions for case '%s'", inserted, name);
}

CASE_PARAMS(efficient_sort_tree, invariants_after_each_insertion, TreeCase, tree_cases)

ParameterizedTest(TreeCase *c, efficient_sort_tree, invariants_after_each_insertion) {
    RedBlackTree *tree = rb_empty();
    size_t i;
    size_t j;
    IntSequence *sequence;
    cr_assert_not_null(tree, "rb_empty should return a present tree for case '%s'", c->name);
    cr_expect_null(rb_root(tree), "empty tree should have no root for case '%s'", c->name);

    for (i = 0; i < c->length; i++) {
        RedBlackTree *inserted = rb_insert(tree, c->values[i]);
        cr_assert_not_null(inserted, "rb_insert(%d) should succeed for case '%s'", c->values[i],
                           c->name);
        tree = inserted;
        expect_llrb(tree, i + 1, c->name);
    }

    sequence = rb_to_sequence(tree);
    cr_assert_not_null(sequence, "rb_to_sequence should return a sequence for case '%s'", c->name);
    cr_expect_eq(sequence->length, c->length,
                 "rb_to_sequence should emit every insertion for case '%s'", c->name);
    for (i = 1; i < sequence->length; i++) {
        cr_expect_leq(sequence->values[i - 1], sequence->values[i],
                      "in-order should be non-decreasing at %zu for case '%s'", i, c->name);
    }
    for (i = 0; i < c->length; i++) {
        size_t wanted = 0;
        size_t found = 0;
        for (j = 0; j < c->length; j++) {
            wanted += (size_t)(c->values[j] == c->values[i]);
            found += (size_t)(sequence->values[j] == c->values[i]);
        }
        cr_expect_eq(found, wanted, "in-order should preserve the frequency of %d for case '%s'",
                     c->values[i], c->name);
    }
    free(sequence->values);
    free(sequence);
    rb_free(tree);
}

static RedBlackTree *build_tree(const int *values, size_t length) {
    RedBlackTree *tree = rb_empty();
    size_t i;
    for (i = 0; tree != NULL && i < length; i++) {
        tree = rb_insert(tree, values[i]);
    }
    return tree;
}

Test(efficient_sort_tree, rb_to_sequence_should_return_present_empty_for_empty_tree) {
    RedBlackTree *tree = rb_empty();
    IntSequence *sequence;
    cr_assert_not_null(tree, "rb_empty should return a present tree");
    cr_expect_null(rb_root(tree), "empty tree should have no root");
    sequence = rb_to_sequence(tree);
    cr_assert_not_null(sequence,
                       "rb_to_sequence of an empty tree should return present empty, not absent");
    cr_expect_eq(sequence->length, 0, "empty tree should emit zero elements");
    cr_expect_null(sequence->values, "empty tree should keep values NULL");
    free(sequence->values);
    free(sequence);
    rb_free(tree);
}

Test(efficient_sort_tree, should_rotate_left_for_ascending_pair) {
    static const int values[] = {1, 2};
    RedBlackTree *tree = build_tree(values, 2);
    const RedBlackNode *root;
    cr_assert_not_null(tree, "[1, 2] should build a tree");
    root = rb_root(tree);
    cr_assert_not_null(root, "[1, 2] should have a root");
    cr_expect_eq(rb_key(root), 2, "[1, 2] should rotate left so the root is 2");
    cr_expect(!rb_is_red(root), "[1, 2] should have a black root");
    cr_assert_not_null(rb_left(root), "[1, 2] should have a left child");
    cr_expect_eq(rb_key(rb_left(root)), 1, "[1, 2] should have 1 as left child");
    cr_expect(rb_is_red(rb_left(root)), "[1, 2] should have a red left child");
    cr_expect_null(rb_right(root), "[1, 2] should have no right child");
    rb_free(tree);
}

static void expect_balanced_three(const int *values, const char *name) {
    RedBlackTree *tree = build_tree(values, 3);
    const RedBlackNode *root;
    cr_assert_not_null(tree, "%s should build a tree", name);
    root = rb_root(tree);
    cr_assert_not_null(root, "%s should have a root", name);
    cr_expect_eq(rb_key(root), 2, "%s should have 2 as root", name);
    cr_assert_not_null(rb_left(root), "%s should have a left child", name);
    cr_assert_not_null(rb_right(root), "%s should have a right child", name);
    cr_expect_eq(rb_key(rb_left(root)), 1, "%s should have 1 as left child", name);
    cr_expect_eq(rb_key(rb_right(root)), 3, "%s should have 3 as right child", name);
    cr_expect(!rb_is_red(root), "%s should have a black root", name);
    cr_expect(!rb_is_red(rb_left(root)), "%s should have a black left child", name);
    cr_expect(!rb_is_red(rb_right(root)), "%s should have a black right child", name);
    rb_free(tree);
}

Test(efficient_sort_tree, should_rotate_right_and_flip_colors_for_descending_triple) {
    static const int values[] = {3, 2, 1};
    expect_balanced_three(values, "[3, 2, 1]");
}

Test(efficient_sort_tree, should_apply_combined_rotations_for_zigzag_triple) {
    static const int values[] = {3, 1, 2};
    expect_balanced_three(values, "[3, 1, 2]");
}
