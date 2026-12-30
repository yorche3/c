#include "distributed_sort.h"

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int *data;
    size_t length;
} Bucket;

/*
 * Maximo de una secuencia no vacia: iniciar con data[0], recorrer el resto
 * y conservar el mayor. Lo comparten Bucket, Counting y Radix.
 */
static int maximum(const IntSequence *arr) {
    int result = arr->data[0];
    for (size_t i = 1; i < arr->length; ++i) {
        if (arr->data[i] > result) {
            result = arr->data[i];
        }
    }
    return result;
}

/*
 * Indice floor(value * bucket_count / (max_value + 1)).
 * Descomponer bucket_count en cociente y resto respecto al divisor; sumar
 * esos pares segun los bits de value y duplicarlos para el siguiente bit.
 * Normalizar cada resto sin desbordar la suma ni formar el producto completo.
 */
static size_t bucket_index(int value, size_t bucket_count, int max_value) {
    uintmax_t divisor = (uintmax_t)max_value + 1;
    uintmax_t quotient = (uintmax_t)bucket_count / divisor;
    uintmax_t remainder = (uintmax_t)bucket_count % divisor;
    uintmax_t index = 0;
    uintmax_t fraction = 0;
    uintmax_t multiplier = (uintmax_t)value;

    while (multiplier > 0) {
        if (multiplier % 2 != 0) {
            index += quotient;
            if (fraction >= divisor - remainder) {
                fraction -= divisor - remainder;
                ++index;
            } else {
                fraction += remainder;
            }
        }
        multiplier /= 2;
        if (multiplier > 0) {
            quotient *= 2;
            if (remainder >= divisor - remainder) {
                remainder -= divisor - remainder;
                ++quotient;
            } else {
                remainder += remainder;
            }
        }
    }
    return (size_t)index;
}

/*
 * Insercion estable de una cubeta: para cada key, desplazar a la derecha los
 * valores mayores y colocarla en el hueco; j > 0 evita restar bajo cero.
 */
static void insertion_sort(int *arr, size_t length) {
    for (size_t i = 1; i < length; ++i) {
        int key = arr[i];
        size_t j = i;
        while (j > 0 && arr[j - 1] > key) {
            arr[j] = arr[j - 1];
            --j;
        }
        arr[j] = key;
    }
}

/*
 * Bucket: hallar el maximo, distribuir en n intervalos, ordenar cada cubeta
 * por insercion y reunirlas en arr->data. El llamador conserva la secuencia;
 * las reservas auxiliares se liberan tambien si falla la segunda reserva.
 */
IntSequence *bucket_sort(IntSequence *arr) {
    if (arr == NULL) {
        return NULL;
    }
    size_t n = arr->length;
    if (n <= 1) {
        return arr;
    }

    if (n > SIZE_MAX / sizeof(Bucket) || n > SIZE_MAX / sizeof(int)) {
        return NULL;
    }
    Bucket *buckets = calloc(n, sizeof(*buckets));
    if (buckets == NULL) {
        return NULL;
    }
    int *storage = malloc(n * sizeof(*storage));
    if (storage == NULL) {
        free(buckets);
        return NULL;
    }

    /* Contar por cubeta, asignar segmentos exactos y distribuir los valores. */
    int max_value = maximum(arr);
    for (size_t i = 0; i < n; ++i) {
        ++buckets[bucket_index(arr->data[i], n, max_value)].length;
    }
    size_t offset = 0;
    for (size_t i = 0; i < n; ++i) {
        buckets[i].data = storage + offset;
        offset += buckets[i].length;
        buckets[i].length = 0;
    }
    for (size_t i = 0; i < n; ++i) {
        Bucket *bucket = &buckets[bucket_index(arr->data[i], n, max_value)];
        bucket->data[bucket->length++] = arr->data[i];
    }

    size_t pos = 0;
    for (size_t i = 0; i < n; ++i) {
        insertion_sort(buckets[i].data, buckets[i].length);
        for (size_t j = 0; j < buckets[i].length; ++j) {
            arr->data[pos++] = buckets[i].data[j];
        }
    }
    free(storage);
    free(buckets);
    return arr;
}

/*
 * Shell: para cada gap, insertar por desplazamientos en las subsecuencias
 * separadas por esa brecha; dividir gap entre dos hasta completar la pasada 1.
 */
IntSequence *shell_sort(IntSequence *arr) {
    if (arr == NULL) {
        return NULL;
    }
    size_t n = arr->length;
    if (n <= 1) {
        return arr;
    }
    size_t gap = n / 2;
    while (gap > 0) {
        for (size_t i = gap; i < n; ++i) {
            int temp = arr->data[i];
            size_t j = i;
            while (j >= gap && arr->data[j - gap] > temp) {
                arr->data[j] = arr->data[j - gap];
                j -= gap;
            }
            arr->data[j] = temp;
        }
        gap /= 2;
    }
    return arr;
}

/*
 * Counting: contar frecuencias, acumularlas y colocar de derecha a izquierda
 * en output; copiar el resultado al buffer del llamador y liberar auxiliares.
 * size_t representa tanto los contadores como las posiciones de la secuencia.
 */
IntSequence *counting_sort(IntSequence *arr) {
    if (arr == NULL) {
        return NULL;
    }
    size_t n = arr->length;
    if (n <= 1) {
        return arr;
    }
    int max_value = maximum(arr);
    uintmax_t range = (uintmax_t)max_value + 1;
    if (range > SIZE_MAX / sizeof(size_t) || n > SIZE_MAX / sizeof(int)) {
        return NULL;
    }
    size_t k = (size_t)range;
    size_t *count = calloc(k, sizeof(*count));
    if (count == NULL) {
        return NULL;
    }
    int *output = malloc(n * sizeof(*output));
    if (output == NULL) {
        free(count);
        return NULL;
    }
    for (size_t i = 0; i < n; ++i) {
        count[arr->data[i]]++;
    }
    for (size_t i = 1; i < k; ++i) {
        count[i] += count[i - 1];
    }
    for (size_t i = n; i > 0; --i) {
        int x = arr->data[i - 1];
        output[--count[x]] = x;
    }
    memcpy(arr->data, output, n * sizeof(*output));
    free(count);
    free(output);
    return arr;
}

/*
 * Pasada decimal estable con exp > 0: contar digitos, acumular frecuencias
 * y recorrer input de derecha a izquierda para colocarlos en output.
 * Los buffers son distintos y output dispone de length elementos.
 */
static void counting_sort_by_digit(const int *input, size_t length, int exp,
                                   int *output) {
    size_t count[10] = {0};
    for (size_t i = 0; i < length; ++i) {
        count[(input[i] / exp) % 10]++;
    }
    for (size_t i = 1; i < 10; ++i) {
        count[i] += count[i - 1];
    }
    for (size_t i = length; i > 0; --i) {
        int digit = (input[i - 1] / exp) % 10;
        output[--count[digit]] = input[i - 1];
    }
}

/*
 * Radix LSD: hallar el maximo y aplicar pasadas estables desde unidades;
 * cada salida se copia a arr->data para alimentar la siguiente pasada.
 * Antes de multiplicar exp por 10 se comprueba si quedan digitos.
 */
IntSequence *radix_sort(IntSequence *arr) {
    if (arr == NULL) {
        return NULL;
    }
    size_t n = arr->length;
    if (n <= 1) {
        return arr;
    }
    int max_value = maximum(arr);
    if (max_value == 0) {
        return arr;
    }
    if (n > SIZE_MAX / sizeof(int)) {
        return NULL;
    }
    int exp = 1;
    int *buffer = malloc(n * sizeof(*buffer));
    if (buffer == NULL) {
        return NULL;
    }
    while (max_value / exp > 0) {
        counting_sort_by_digit(arr->data, n, exp, buffer);
        memcpy(arr->data, buffer, n * sizeof(*buffer));
        if (exp > max_value / 10) {
            break;
        }
        exp *= 10;
    }
    free(buffer);
    return arr;
}
