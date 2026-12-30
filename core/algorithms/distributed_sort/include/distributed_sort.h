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
 * integers. On success, each operation returns the sequence sorted in place.
 * NULL denotes absent input, allocation failure, or an unrepresentable
 * allocation size; on failure the caller's data remains unchanged.
 */
/*
 * Conteo acumulado y colocacion estable de derecha a izquierda.
 * Tiempo O(n + k), espacio O(n + k), con k = max_value + 1.
 */
IntSequence *counting_sort(IntSequence *arr);

/*
 * Pasadas LSD decimales estables; tiempo O(n + d(n + 10)) y espacio O(n + 10),
 * con d pasadas. Si el maximo es cero no se realizan pasadas.
 */
IntSequence *radix_sort(IntSequence *arr);

/*
 * n cubetas por rango, insercion propia y reunion en orden.
 * Tiempo O(n^2) en el peor caso y espacio O(n).
 */
IntSequence *bucket_sort(IntSequence *arr);

/*
 * Insercion con brechas reducidas a la mitad hasta 1.
 * Tiempo O(n^2) en el peor caso y espacio auxiliar O(1).
 */
IntSequence *shell_sort(IntSequence *arr);

#endif
