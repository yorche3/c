#ifndef EfficientSort_H
#define EfficientSort_H

#include <stdbool.h>
#include <stddef.h>

typedef struct {
    int *values;
    size_t length;
} IntSequence;

/* Tipos opacos: `test/` solo ve la vista de lectura y no puede mutar enlaces ni colores. */
typedef struct RedBlackNode RedBlackNode;
typedef struct RedBlackTree RedBlackTree;

/*
 * `NULL` denota ausencia; `[]` presente tiene `length == 0` y `values == NULL`.
 * Quick y Heap ordenan in-situ; Merge y Rojo-Negro devuelven una secuencia nueva
 * propiedad del llamador (liberar `values` y la estructura con `free()`).
 */
IntSequence *quick_sort(IntSequence *arr);
IntSequence *merge_sort(const IntSequence *arr);
IntSequence *heap_sort(IntSequence *arr);
IntSequence *red_black_tree_sort(const IntSequence *arr);

/*
 * Superficie de prueba para Heap (Vía B, porque `test/` compila separado del `.c`):
 * `sift_down` exige `n <= arr->length` y `root < n` (límites inválidos devuelven `NULL`
 * sin mutar); `heap_build` acepta cualquier secuencia presente.
 */
IntSequence *heap_build(IntSequence *arr);
IntSequence *sift_down(IntSequence *arr, size_t n, size_t root);

/*
 * Superficie de inspección del LLRB (Vía B) sin exponer una API pública de árbol:
 * permite a `test/` validar invariantes tras cada inserción manteniendo `Node` opaco.
 * `rb_empty` y `rb_insert` devuelven `NULL` ante fallo de memoria sin mutar el árbol;
 * `rb_to_sequence` entrega una secuencia nueva y `rb_free(NULL)` es seguro.
 * Los inspectores esperan un nodo no nulo (`NULL` indica hijo ausente `NIL`).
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
