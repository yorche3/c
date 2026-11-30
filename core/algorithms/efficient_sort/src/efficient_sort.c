#include "efficient_sort.h"

#include <stdlib.h>
#include <string.h>

typedef enum {
    RED,
    BLACK
} RedBlackColor;

struct RedBlackNode {
    int key;
    size_t count;
    RedBlackColor color;
    RedBlackNode *left;
    RedBlackNode *right;
};

struct RedBlackTree {
    RedBlackNode *root;
};

/*
 * Partición Hoare con pivote central: devuelve la frontera `j` (`low <= j < high`),
 * no la posición final del pivote.
 */
static size_t partition(int *values, size_t low, size_t high) {
    int pivot = values[low + (high - low) / 2];
    size_t i = low;
    size_t j = high;
    for (;;) {
        while (i < high && values[i] < pivot) i++;
        while (j > low && values[j] > pivot) j--;
        if (i >= j) return j;
        int held = values[i];
        values[i] = values[j];
        values[j] = held;
        i++;
        j--;
    }
}

/* Recurre sobre la partición menor e itera en la mayor: pila acotada en O(log n). */
static void quick_help(int *values, size_t low, size_t high) {
    while (low < high) {
        size_t split = partition(values, low, high);
        if (split - low < high - split - 1) {
            quick_help(values, low, split);
            low = split + 1;
        } else {
            quick_help(values, split + 1, high);
            high = split;
        }
    }
}

IntSequence *quick_sort(IntSequence *arr) {
    if (arr == NULL) return NULL;
    if (arr->length > 1) {
        quick_help(arr->values, 0, arr->length - 1);
    }
    return arr;
}

/* Fusión estable: `<=` prioriza la mitad izquierda para conservar el orden en empates. */
static void merge_runs(int *arr, int *buf, size_t low, size_t mid, size_t high) {
    size_t i = low;
    size_t j = mid + 1;
    size_t k = low;
    while (i <= mid && j <= high) {
        if (arr[i] <= arr[j]) {
            buf[k++] = arr[i++];
        } else {
            buf[k++] = arr[j++];
        }
    }
    while (i <= mid) buf[k++] = arr[i++];
    while (j <= high) buf[k++] = arr[j++];
    for (i = low; i <= high; i++) arr[i] = buf[i];
}

static void merge_help(int *arr, int *buf, size_t low, size_t high) {
    if (low < high) {
        size_t mid = low + (high - low) / 2;
        merge_help(arr, buf, low, mid);
        merge_help(arr, buf, mid + 1, high);
        merge_runs(arr, buf, low, mid, high);
    }
}

IntSequence *merge_sort(const IntSequence *arr) {
    if (arr == NULL) return NULL;
    IntSequence *result = malloc(sizeof(*result));
    if (result == NULL) return NULL;
    result->values = NULL;
    result->length = arr->length;
    if (arr->length > 0) {
        result->values = malloc(arr->length * sizeof(*result->values));
        if (result->values == NULL) {
            free(result);
            return NULL;
        }
        memcpy(result->values, arr->values, arr->length * sizeof(*result->values));
        if (arr->length > 1) {
            int *buf = malloc(arr->length * sizeof(*buf));
            if (buf == NULL) {
                free(result->values);
                free(result);
                return NULL;
            }
            merge_help(result->values, buf, 0, arr->length - 1);
            free(buf);
        }
    }
    return result;
}

/* Descenso iterativo del max-heap plano en O(1) auxiliar (hijos `2i + 1`, `2i + 2`). */
static void sift_down_inner(int *values, size_t n, size_t root) {
    size_t current = root;
    while (current < n / 2) {
        size_t left = 2 * current + 1;
        size_t largest = left;
        size_t right = left + 1;
        if (right < n && values[right] > values[largest]) largest = right;
        if (values[largest] <= values[current]) return;
        int held = values[current];
        values[current] = values[largest];
        values[largest] = held;
        current = largest;
    }
}

IntSequence *heap_build(IntSequence *arr) {
    if (arr == NULL) return NULL;
    if (arr->length <= 1) return arr;
    size_t i = arr->length / 2;
    while (i > 0) {
        i--;
        sift_down_inner(arr->values, arr->length, i);
    }
    return arr;
}

IntSequence *sift_down(IntSequence *arr, size_t n, size_t root) {
    if (arr == NULL || n == 0 || n > arr->length || root >= n) return NULL;
    sift_down_inner(arr->values, n, root);
    return arr;
}

IntSequence *heap_sort(IntSequence *arr) {
    if (arr == NULL) return NULL;
    if (arr->length <= 1) return arr;
    heap_build(arr);
    size_t end = arr->length;
    while (end > 1) {
        end--;
        int top = arr->values[0];
        arr->values[0] = arr->values[end];
        arr->values[end] = top;
        sift_down_inner(arr->values, end, 0);
    }
    return arr;
}

/* Un nodo rojo por clave distinta; los duplicados solo incrementan `count`. */
static RedBlackNode *new_node(int key) {
    RedBlackNode *node = malloc(sizeof(*node));
    if (node == NULL) return NULL;
    node->key = key;
    node->count = 1;
    node->left = NULL;
    node->right = NULL;
    node->color = RED;
    return node;
}

static bool is_red(const RedBlackNode *node) {
    return node != NULL && node->color == RED;
}

static RedBlackNode *rotate_left(RedBlackNode *node) {
    RedBlackNode *child = node->right;
    node->right = child->left;
    child->left = node;
    child->color = node->color;
    node->color = RED;
    return child;
}

static RedBlackNode *rotate_right(RedBlackNode *node) {
    RedBlackNode *child = node->left;
    node->left = child->right;
    child->right = node;
    child->color = node->color;
    node->color = RED;
    return child;
}

/* Invierte el color del padre y de sus hijos rojos al dividir un 4-nodo lógico. */
static void flip_colors(RedBlackNode *node) {
    node->color = node->color == RED ? BLACK : RED;
    if (node->left != NULL) {
        node->left->color = node->left->color == RED ? BLACK : RED;
    }
    if (node->right != NULL) {
        node->right->color = node->right->color == RED ? BLACK : RED;
    }
}

/*
 * Inserción LLRB recursiva: recibe `fresh` preasignado para evitar `malloc` dentro
 * de la recursión (si falla memoria antes de entrar, el árbol queda intacto).
 */
static RedBlackNode *llrb_insert(RedBlackNode *node, int key, RedBlackNode *fresh,
                                 bool *used) {
    if (node == NULL) {
        *used = true;
        return fresh;
    }
    if (key < node->key) {
        node->left = llrb_insert(node->left, key, fresh, used);
    } else if (key > node->key) {
        node->right = llrb_insert(node->right, key, fresh, used);
    } else {
        node->count++;
    }

    if (is_red(node->right) && !is_red(node->left)) node = rotate_left(node);
    if (is_red(node->left) && is_red(node->left->left)) node = rotate_right(node);
    if (is_red(node->left) && is_red(node->right)) flip_colors(node);

    return node;
}

static void free_nodes(RedBlackNode *node) {
    if (node == NULL) return;
    free_nodes(node->left);
    free_nodes(node->right);
    free(node);
}

/* Emisión in-order: escribe cada clave tantas veces como indica `count`. */
static void emit_in_order(const RedBlackNode *node, IntSequence *seq) {
    if (node == NULL) return;
    emit_in_order(node->left, seq);
    for (size_t i = 0; i < node->count; i++) {
        seq->values[seq->length++] = node->key;
    }
    emit_in_order(node->right, seq);
}

static size_t total_count(const RedBlackNode *node) {
    if (node == NULL) return 0;
    return node->count + total_count(node->left) + total_count(node->right);
}

RedBlackTree *rb_empty(void) {
    RedBlackTree *tree = malloc(sizeof(*tree));
    if (tree == NULL) return NULL;
    tree->root = NULL;
    return tree;
}

RedBlackTree *rb_insert(RedBlackTree *tree, int key) {
    bool used = false;
    if (tree == NULL) return NULL;
    RedBlackNode *fresh = new_node(key);
    if (fresh == NULL) return NULL;
    tree->root = llrb_insert(tree->root, key, fresh, &used);
    if (!used) free(fresh);
    if (tree->root != NULL) tree->root->color = BLACK;
    return tree;
}

IntSequence *rb_to_sequence(const RedBlackTree *tree) {
    if (tree == NULL) return NULL;
    size_t total = total_count(tree->root);
    IntSequence *seq = malloc(sizeof(*seq));
    if (seq == NULL) return NULL;
    seq->values = NULL;
    seq->length = 0;
    if (total > 0) {
        seq->values = malloc(total * sizeof(*seq->values));
        if (seq->values == NULL) {
            free(seq);
            return NULL;
        }
    }
    emit_in_order(tree->root, seq);
    return seq;
}

void rb_free(RedBlackTree *tree) {
    if (tree == NULL) return;
    free_nodes(tree->root);
    free(tree);
}

const RedBlackNode *rb_root(const RedBlackTree *tree) {
    if (tree == NULL) return NULL;
    return tree->root;
}

int rb_key(const RedBlackNode *node) {
    if (node == NULL) return 0;
    return node->key;
}

size_t rb_count(const RedBlackNode *node) {
    if (node == NULL) return 0;
    return node->count;
}

bool rb_is_red(const RedBlackNode *node) {
    if (node == NULL) return false;
    return node->color == RED;
}

const RedBlackNode *rb_left(const RedBlackNode *node) {
    if (node == NULL) return NULL;
    return node->left;
}

const RedBlackNode *rb_right(const RedBlackNode *node) {
    if (node == NULL) return NULL;
    return node->right;
}

/* Inserta todos los valores en el LLRB y emite la secuencia ordenada en O(n). */
IntSequence *red_black_tree_sort(const IntSequence *arr) {
    if (arr == NULL) return NULL;
    RedBlackTree *tree = rb_empty();
    if (tree == NULL) return NULL;
    for (size_t i = 0; i < arr->length; i++) {
        if (rb_insert(tree, arr->values[i]) == NULL) {
            rb_free(tree);
            return NULL;
        }
    }
    IntSequence *seq = rb_to_sequence(tree);
    rb_free(tree);
    return seq;
}
