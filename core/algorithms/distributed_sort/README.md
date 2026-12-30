# Distributed Sort — C

Implementación de la especificación `09_Distributed_Sort` (`docs/core/algorithms/09_Distributed_Sort.md` del monorepo) en **C99**, compilada con **GCC** y probada con **Criterion**.

Cuatro algoritmos de ordenación sobre secuencias de enteros no negativos: **Counting Sort**, **Radix Sort (LSD decimal)**, **Bucket Sort** y **Shell Sort**. Cada uno se expone como una función propia de `include/distributed_sort.h`; no hay interfaz común ni despachador.

Implementation of the `09_Distributed_Sort` specification (`docs/core/algorithms/09_Distributed_Sort.md` in the monorepo) in **C99**, compiled with **GCC** and tested with **Criterion**.

Four sorting algorithms over sequences of non-negative integers: **Counting Sort**, **Radix Sort (decimal LSD)**, **Bucket Sort** and **Shell Sort**. Each is exposed as its own function in `include/distributed_sort.h`; there is no common interface or dispatcher.

---

## 📂 Archivos y estructura / Files & Structure

| Archivo / File | Propósito / Purpose |
|---|---|
| [`include/distributed_sort.h`](include/distributed_sort.h) | Contrato público: tipo `IntSequence` y las cuatro funciones / Public contract: `IntSequence` type and the four functions |
| [`src/distributed_sort.c`](src/distributed_sort.c) | Implementación y helpers `static` (`maximum`, `bucket_index`, `insertion_sort`, `counting_sort_by_digit`) / Implementation and `static` helpers |
| [`test/distributed_sort_test.c`](test/distributed_sort_test.c) | Suite Criterion: 10 tests que cubren los 14 casos de la especificación / Criterion suite: 10 tests covering the 14 specification cases |
| [`Makefile`](Makefile) | Compilación y ejecución de la suite (`make build`, `make test`, `make clean`) / Build and test runner |
| [`.gitignore`](.gitignore) | Ignora `obj/` y `bin/` / Ignores `obj/` and `bin/` |

**Estructura de directorios / Directory structure:**

```text
distributed_sort/
├── include/
│   └── distributed_sort.h        # Contrato público / public contract
├── src/
│   └── distributed_sort.c        # Implementación / implementation
├── test/
│   └── distributed_sort_test.c   # Suite Criterion / Criterion suite
├── Makefile                      # Compilación y tests / build and tests
├── .gitignore                    # Ignora obj/, bin/
├── obj/                          # Objetos (generado / generated)
├── bin/                          # Ejecutable de tests (generado / generated)
└── README.md                     # Este archivo / this file
```

> **Nota de desviación / Deviation note:** La especificación propone `src/distributed_sort.ext`, `test/distributed_sort_test.ext` y `test/run_tests.ext`. Esta implementación añade `include/distributed_sort.h` porque en C el encabezado es el contrato de la especificación (la tabla «Contrato aparte» de `docs/AGENT_Template.md` del monorepo fija ese criterio), y no tiene `run_tests.ext`: el `Makefile` compila la suite en `bin/run_tests` y Criterion descubre los tests al ejecutarla. El layout `include/` + `src/` + `test/` sigue el de la base `data_structures_basics`.
>
> **Deviation note:** The specification proposes `src/distributed_sort.ext`, `test/distributed_sort_test.ext` and `test/run_tests.ext`. This implementation adds `include/distributed_sort.h` because in C the header is the specification's contract (the "Separate contract" table in the monorepo's `docs/AGENT_Template.md` sets that criterion), and it has no `run_tests.ext`: the `Makefile` builds the suite into `bin/run_tests` and Criterion discovers the tests when that binary runs. The `include/` + `src/` + `test/` layout follows the `data_structures_basics` reference.

---

## 🛠️ Enfoque y construcción / Approach & Build

**ES:** Proyecto creado a mano, sin herramienta de andamiaje del lenguaje. Sigue el patrón de biblioteca de [`data_structures_basics`](../data_structures_basics/README.md): un encabezado público, una implementación y una suite en `test/` que Criterion ejecuta. El `Makefile` toma `pkg-config` para las banderas de Criterion, de modo que la compilación no depende de rutas fijas.

**EN:** Project created by hand, without a language scaffolding tool. It follows the library pattern of [`data_structures_basics`](../data_structures_basics/README.md): a public header, an implementation, and a suite in `test/` run by Criterion. The `Makefile` takes Criterion's flags from `pkg-config`, so the build does not depend on fixed paths.

**ES:** La secuencia de la especificación se representa como un `struct` con puntero y longitud. Las funciones se llaman `counting_sort`, `radix_sort`, `bucket_sort` y `shell_sort`; la notación `módulo.algoritmo` es solo conceptual, porque un encabezado C no crea un espacio de nombres para el enlazador.

**EN:** The specification's sequence is represented as a struct holding a pointer and a length. The functions are named `counting_sort`, `radix_sort`, `bucket_sort` and `shell_sort`; the `module.algorithm` notation is conceptual only, because a C header does not create a namespace for the linker.

---

## 📄 Configuración clave / Key Configuration

### `include/distributed_sort.h` — Contrato / Contract

```c
typedef struct {
    int *data;
    size_t length;
} IntSequence;

IntSequence *counting_sort(IntSequence *arr);
IntSequence *radix_sort(IntSequence *arr);
IntSequence *bucket_sort(IntSequence *arr);
IntSequence *shell_sort(IntSequence *arr);
```

**ES:** La secuencia es **mutable** y **propiedad del llamador**: `data` apunta a `length` enteros no negativos. Un puntero no nulo con `length == 0` es la secuencia vacía; un puntero `NULL` es la entrada ausente. Cada función ordena **in-place** y devuelve el mismo puntero.

**EN:** The sequence is **mutable** and **owned by the caller**: `data` points to `length` non-negative integers. A non-null pointer with `length == 0` is the empty sequence; a `NULL` pointer is absent input. Each function sorts **in place** and returns the same pointer.

### `Makefile`

| Variable | Valor / Value |
|---|---|
| `CC` | `gcc` declarado con `CC ?=`. En la salida real se ve `cc`: `make` ya define `CC` por defecto y `?=` no lo sustituye / Declared `gcc` with `CC ?=`. The real output shows `cc`: `make` already defines `CC` by default and `?=` does not override it |
| `CFLAGS` | `-Wall -Wextra -std=c99 -Iinclude` |
| `CRITERION_CFLAGS` / `CRITERION_LIBS` | `$(shell pkg-config --cflags criterion)` / `--libs criterion` |
| `TEST_BIN` | `bin/run_tests` |

---

## 🚀 Compilación y ejecución / Build & Run

### Requisito / Requirement

```bash
# Linux (Debian/Ubuntu)
sudo apt install gcc make libcriterion-dev
```

### Objetivos del Makefile / Makefile targets

```bash
make build   # Compila la suite / builds the test runner
make test    # Compila y ejecuta la suite / builds and runs the suite
make clean   # Elimina obj/ y bin/ / removes obj/ and bin/
```

**Salida real / Actual output** (`make test`, última ejecución / last run):

```text
mkdir -p obj
cc -Wall -Wextra -std=c99 -Iinclude -pthread -DBXF_STATIC_LIB=1  -c -o obj/src_distributed_sort.o src/distributed_sort.c
cc -Wall -Wextra -std=c99 -Iinclude -pthread -DBXF_STATIC_LIB=1  -c -o obj/test_distributed_sort_test.o test/distributed_sort_test.c
mkdir -p bin
cc -Wall -Wextra -std=c99 -Iinclude -o bin/run_tests obj/src_distributed_sort.o obj/test_distributed_sort_test.o -lcriterion 
./bin/run_tests
[====] Synthesis: Tested: 10 | Passing: 10 | Failing: 0 | Crashing: 0 
```

> **ES:** La compilación no emite warnings con `-Wall -Wextra -std=c99`. Comprobación adicional: `src/distributed_sort.c` con GCC 13.3 (`-Wpedantic -Wshadow -Wconversion -Wsign-conversion`) y con Clang (`-Wpedantic`) no emite avisos; `test/distributed_sort_test.c` con GCC y `-Wpedantic` tampoco.
> **EN:** The build emits no warnings with `-Wall -Wextra -std=c99`. Extra check: `src/distributed_sort.c` with GCC 13.3 (`-Wpedantic -Wshadow -Wconversion -Wsign-conversion`) and with Clang (`-Wpedantic`) emits no warnings; `test/distributed_sort_test.c` with GCC and `-Wpedantic` emits none either.

---

## 🧠 Algoritmos y operaciones / Algorithms & Operations

| Operación / Operation | Entrada → salida / Input → output | Complejidad / Complexity | Notas / Notes |
|---|---|---|---|
| `counting_sort(arr)` | `IntSequence* → IntSequence*` (mismo puntero / same pointer) | Tiempo `Θ(n + k)`; espacio auxiliar `O(n + k)` / Time `Θ(n + k)`; auxiliary space `O(n + k)` | `k = max + 1`. Tabla `size_t` de `k` contadores y buffer de `n` enteros. Estable. / `k = max + 1`. `size_t` table of `k` counters and an `n`-int buffer. Stable. |
| `radix_sort(arr)` | `IntSequence* → IntSequence*` | Tiempo `Θ(n + d(n + 10))`; espacio `O(n + 10)` / Time `Θ(n + d(n + 10))`; space `O(n + 10)` | `d` = dígitos decimales de `max` (≤ 10 para `int`); si `max == 0`, `d = 0`. Un buffer, copiado tras cada pasada. / `d` = decimal digits of `max` (≤ 10 for `int`); if `max == 0`, `d = 0`. One buffer, copied back after each pass. |
| `bucket_sort(arr)` | `IntSequence* → IntSequence*` | Peor caso `O(n²)`; espacio `O(n)` / Worst case `O(n²)`; space `O(n)` | `n` cubetas (para `n > 1`), inserción propia por cubeta y reunión. Un único bloque de `n` enteros dividido en segmentos. / `n` buckets (for `n > 1`), own insertion sort per bucket, then gather. A single block of `n` ints split into segments. |
| `shell_sort(arr)` | `IntSequence* → IntSequence*` | Peor caso `O(n²)`; auxiliar `O(1)` / Worst case `O(n²)`; auxiliary `O(1)` | Brechas `n/2, n/4, …, 1`. No estable. Sin copia de la entrada. / Gaps `n/2, n/4, …, 1`. Not stable. No copy of the input. |

**Notación / Notation:** `n` = longitud; `max` = máximo; `k = max + 1`; `d` = pasadas; `b = 10`.

### Counting Sort

**ES:** *Idea:* si las claves son enteros pequeños, basta contar cuántas veces aparece cada una y calcular dónde termina cada grupo. *Pasos:* (1) contar frecuencias en `count[0..max]`; (2) acumular: `count[i]` pasa a ser el número de elementos `≤ i`, es decir, el final exclusivo del grupo `i`; (3) recorrer la entrada **de derecha a izquierda**, colocar cada valor en `output[--count[v]]`. *Invariante:* al procesar un elemento, `count[v]` es la posición libre más alta del grupo `v` dentro de la salida. Como cada grupo se llena de atrás hacia adelante, los iguales conservan su orden (estabilidad). *Terminación:* los tres bucles recorren un número finito de índices. *Coste:* cada elemento se visita una vez por bucle y la tabla se recorre una vez: `Θ(n + k)` en todos los casos. Su coste no depende del orden de la entrada, sino del rango `k`.

*Ejemplo razonado / Worked example:* entrada `[3a, 1, 0, 3b]` (las etiquetas `a`, `b` solo distinguen los dos `3`). Frecuencias `[1, 1, 0, 2]`; acumuladas `[1, 2, 2, 4]`.

```text
3b -> output[3]   0 -> output[0]   1 -> output[1]   3a -> output[2]
resultado / result: [0, 1, 3a, 3b]
```

Al colocar `3b` primero, ocupa la última posición de su grupo; `3a` llega después y ocupa la anterior: por eso `3a` queda antes de `3b`.

**EN:** *Idea:* when keys are small integers, count how many times each appears and compute where each group ends. *Steps:* (1) count frequencies into `count[0..max]`; (2) prefix-sum: `count[i]` becomes the number of elements `≤ i`, the exclusive end of group `i`; (3) traverse the input **right to left**, placing each value at `output[--count[v]]`. *Invariant:* when an element is processed, `count[v]` is the highest free slot of group `v` in the output. Each group fills from back to front, so equal values keep their order (stability). *Termination:* the three loops run over a finite index range. *Cost:* each element is visited once per loop and the table is traversed once: `Θ(n + k)` in every case. The cost depends on the range `k`, not on the input order.

**ES:** Nota sobre el ejemplo: con enteros iguales, la etiqueta `a`/`b` es solo un recurso para razonar; la función no ve identidades.

**EN:** Note on the example: with equal integers, the `a`/`b` tag is only a reasoning device; the function cannot see identities.

### Radix Sort (LSD decimal)

**ES:** *Idea:* ordenar por dígitos, del menos significativo al más significativo, usando en cada pasada un conteo estable. *Pasos:* para `exp = 1, 10, 100, …` mientras `max / exp > 0`, reordenar la secuencia por el dígito `(x / exp) % 10`; después de cada pasada se copia el resultado a la secuencia. *Invariante:* tras la pasada que procesa el dígito `j`, la secuencia está ordenada por los dígitos `0..j` (la estabilidad mantiene el orden anterior dentro de cada grupo de dígito). *Terminación:* `exp` crece por 10 y el bucle se detiene cuando `exp > max / 10`, antes de que `exp * 10` supere `max`; con `int` hay como mucho 10 pasadas. *Coste:* `d` pasadas de `Θ(n + 10)` más la búsqueda del máximo `Θ(n)`: `Θ(n + d(n + 10))`. Con `max == 0` no hay pasadas.

*Ejemplo razonado / Worked example:* entrada `[31, 13, 22]`.

```text
por unidades / units: 31(1), 22(2), 13(3) -> [31, 22, 13]
por decenas / tens:   13(1), 22(2), 31(3) -> [13, 22, 31]
```

Este ejemplo no ejercita la estabilidad, porque cada decena es distinta. Para verla, con entrada `[23, 21, 13]`:

```text
por unidades / units: 23(3), 21(1), 13(3) -> [21, 23, 13]   (23 antes que 13: orden de entrada)
por decenas / tens:   21(2), 23(2), 13(1) -> [13, 21, 23]   (21 y 23 conservan su orden de unidades)
```

**EN:** *Idea:* sort by digits from least to most significant, using a stable count in each pass. *Steps:* for `exp = 1, 10, 100, …` while `max / exp > 0`, reorder the sequence by digit `(x / exp) % 10`; after each pass the result is copied back. *Invariant:* after the pass for digit `j`, the sequence is ordered by digits `0..j`; stability keeps the previous order within each digit group. *Termination:* `exp` grows by 10 and the loop stops when `exp > max / 10`, before `exp * 10` could exceed `max`; with `int` there are at most 10 passes. *Cost:* `d` passes of `Θ(n + 10)` plus the maximum search `Θ(n)`: `Θ(n + d(n + 10))`. With `max == 0` there are no passes.

### Bucket Sort

**ES:** *Idea:* repartir los valores en `n` intervalos de rango ordenados; cada intervalo es pequeño y se ordena aparte; al concatenar los intervalos en orden, el resultado queda ordenado. *Pasos:* con `max` hallado, la cubeta de `x` es `floor(x * n / (max + 1))`; se ordena cada cubeta por inserción y se concatenan. *Invariante:* todo valor de la cubeta `i` es menor que todo valor de la cubeta `i + 1`, porque la función de cubeta es no decreciente. *Terminación:* un bucle por elementos, otro por cubetas, cada uno finito. *Coste:* la distribución es lineal; el peor caso aparece cuando muchos valores caen en una misma cubeta y llegan en orden inverso, y la inserción cuesta `O(m²)` en esa cubeta de tamaño `m`: `O(n²)`. El caso medio es mejor, pero no se promete aquí.

*Ejemplo razonado / Worked example:* entrada `[7, 3, 6, 2]`, `n = 4`, `max = 7`, `max + 1 = 8`: la cubeta de `x` es `floor(x * 4 / 8) = floor(x / 2)`.

```text
bucket 1: [3, 2] -> insertion -> [2, 3]
bucket 3: [7, 6] -> insertion -> [6, 7]
concatenar / concatenate -> [2, 3, 6, 7]
```

**EN:** *Idea:* spread the values over `n` range intervals that are themselves ordered; each interval is small and sorted separately; concatenating the intervals in order yields a sorted result. *Steps:* with `max` found, the bucket of `x` is `floor(x * n / (max + 1))`; sort each bucket by insertion and concatenate. *Invariant:* every value in bucket `i` is smaller than every value in bucket `i + 1`, because the bucket function is nondecreasing. *Termination:* one loop over elements and one over buckets, each finite. *Cost:* distribution is linear; the worst case arises when many values fall into one bucket in reverse order, and insertion then costs `O(m²)` for a bucket of size `m`: `O(n²)`. The average case is better, but it is not promised here.

### Shell Sort

**ES:** *Idea:* insertion sort aplicado a subsecuencias separadas por una brecha; las brechas grandes mueven valores lejos y las pequeñas terminan el trabajo. *Pasos:* `gap = n / 2`; para cada `i` desde `gap`, desplazar `arr[i]` hacia atrás de `gap` en `gap` mientras el anterior sea mayor; después `gap /= 2` hasta llegar a `1`. *Invariante:* tras cada pasada con brecha `g`, cada subsecuencia `arr[r], arr[r+g], …` está ordenada. *Terminación:* `gap` se divide por dos y llega a `0`. *Coste:* la última pasada con `gap = 1` es una inserción completa; en la secuencia de mitades de esta referencia el peor caso es `O(n²)` y la memoria auxiliar es `O(1)`. Otras secuencias de brechas tienen otras cotas; no se trasladan aquí.

*Ejemplo razonado / Worked example:* entrada `[5, 1, 4, 2]`.

```text
gap = 2: [5, 1, 4, 2] -> [4, 1, 5, 2]   (subsecuencias / subsequences: [5, 4] y [1, 2])
gap = 1: [4, 1, 5, 2] -> [1, 2, 4, 5]
```

**EN:** *Idea:* insertion sort applied to subsequences separated by a gap; large gaps move values far, and small gaps finish the work. *Steps:* `gap = n / 2`; for each `i` from `gap`, shift `arr[i]` back by `gap` while the predecessor is larger; then `gap /= 2` until `1`. *Invariant:* after each pass with gap `g`, every subsequence `arr[r], arr[r+g], …` is sorted. *Termination:* `gap` is halved until it reaches `0`. *Cost:* the final pass with `gap = 1` is a full insertion sort; for this reference's halving sequence the worst case is `O(n²)` and auxiliary memory is `O(1)`. Other gap sequences have other bounds, which are not transferred here.

---

## 🧩 Decisiones de diseño / Design decisions

| Decisión / Decision | Alternativa considerada / Alternative | Razón / Reason |
|---|---|---|
| Ordenar **in-place** y devolver el mismo puntero | Devolver una secuencia nueva | La especificación admite ambas formas si se conserva el contrato. Un resultado in-place evita una segunda reserva para el llamador; las copias internas de Counting y Radix se liberan antes de volver |
| `IntSequence { int *data; size_t length; }` | Pasar `int *` y `size_t` por separado | Un solo parámetro agrupa datos y longitud y deja un lugar explícito para distinguir ausencia (`NULL`) de vacío (`length == 0`) |
| Cubetas como un bloque de `n` enteros dividido en segmentos | `n` reservas `malloc` separadas | Una reserva para el almacenamiento y un conteo previo dan segmentos exactos y evitan fragmentación; el coste asintótico es el mismo `O(n)` |
| Índice de cubeta con `uintmax_t` por descomposición | Calcular `x * n / (max + 1)` directamente | El producto puede desbordar `int` o `size_t`. La descomposición calcula el mismo cociente entero sin formar el producto completo |
| Pasada de Radix con un buffer reutilizado y `memcpy` | Intercambiar punteros entre buffers | Un solo buffer simplifica la propiedad de memoria; el `memcpy` cuesta `O(n)` por pasada, dentro del término `n` de `Θ(n + d(n + 10))` |
| Suite Criterion en un único archivo, un `Test` por grupo de casos | Un archivo por algoritmo | Los cuatro algoritmos comparten los mismos casos comunes; separarlos duplicaría fixtures sin añadir cobertura |

---

## 🔀 Adaptaciones idiomáticas / Idiomatic adaptations

| Especificación / Specification | Adaptación / Adaptation | Justificación / Justification |
|---|---|---|
| «Entrada nula devuelve el indicador de fallo … (por ejemplo, `-1` cuando el tipo lo permite)» | Devuelve `NULL` (`IntSequence *`) | El tipo de retorno es un puntero y `NULL` no colisiona con ningún resultado válido, que siempre es un puntero no nulo. `-1` no es representable sin convertir el tipo de retorno |
| `output` como secuencia nueva, `return output` | Resultado en `arr->data`; Counting y Radix escriben en un buffer temporal y lo copian de vuelta | La especificación permite «una salida nueva o una modificación in-place» si se conserva el contrato. El mismo orden, la misma estabilidad y el mismo coste |
| `buckets = n empty sequences` | Un bloque de `n` enteros dividido en `n` segmentos, con tamaños contados antes | C no tiene secuencias dinámicas. El orden de inserción dentro de cada cubeta y la reunión son los de la referencia |
| `floor(x * n / (max + 1))` | Cociente calculado por descomposición binaria de `x` con `uintmax_t` | Evita el desbordamiento de `x * n` y de `max + 1` que exige la especificación. Es el mismo entero (verificado contra la fórmula exacta en pruebas auxiliares, fuera del repositorio) |
| `count` como arreglo de enteros indexado por el valor | Contadores `size_t` indexados por `int` no negativo; `calloc` de `k = max + 1` elementos con guarda de desbordamiento | Los índices de C son `size_t`; la guarda evita que `k * sizeof` desborde. Un `max` grande exige memoria proporcional a `k` |
| `insertion_sort(arr)`: `while j >= 0 and arr[j] > key` | `static insertion_sort(int *, size_t)` con `while (j > 0 && arr[j - 1] > key)` y `j` de tipo `size_t` | Con `size_t` no existe `j < 0`; la guarda `j > 0` evita restar bajo cero. Mismo algoritmo, con longitud explícita porque en C el arreglo no lleva su tamaño |
| `distributed_sort.ext` en `src/`, tests en `test/` con `run_tests.ext` | `include/distributed_sort.h`, `src/distributed_sort.c`, `test/distributed_sort_test.c`, `Makefile` con `bin/run_tests` | Ver nota de desviación en _Archivos y estructura_ |

---

## 🚨 Indicadores de fallo / Failure indicators

| Operación / Operation | Situación de fallo / Failure situation | Indicador / Indicator | Ejemplo / Example |
|---|---|---|---|
| `counting_sort` | `arr == NULL` | `NULL` | `counting_sort(NULL) == NULL` |
| `counting_sort` | Tamaño de reserva fuera de rango (`k` o `n` no caben en `SIZE_MAX`) o `calloc`/`malloc` fallan / Allocation size out of range (`k` or `n` exceed `SIZE_MAX`) or `calloc`/`malloc` fails | `NULL`; `arr->data` sin cambios / `NULL`; `arr->data` unchanged | Reserva fallida: `NULL` antes de tocar los datos / Failed allocation: `NULL` before the data is touched |
| `radix_sort` | `arr == NULL` o `malloc` del buffer falla | `NULL`; datos sin cambios / `NULL`; data unchanged | `radix_sort(NULL) == NULL` |
| `bucket_sort` | `arr == NULL`, tamaño de reserva fuera de rango o falla una reserva | `NULL`; datos sin cambios (las reservas parciales se liberan) / `NULL`; data unchanged (partial allocations freed) | `bucket_sort(NULL) == NULL` |
| `shell_sort` | `arr == NULL` | `NULL` | `shell_sort(NULL) == NULL` |
| Las cuatro / All four | Secuencia vacía (`length == 0`) o unitaria | Devuelve el mismo puntero sin cambios, **no** `NULL` / Returns the same pointer unchanged, **not** `NULL` | `counting_sort(&empty) == &empty` con `length == 0` |
| Las cuatro / All four | Negativos (fuera del dominio común) | No validado: el comportamiento no está definido / Not validated: behaviour is undefined | Counting y Radix indexan con el valor |

**ES:** `NULL` distingue la entrada ausente y los fallos de reserva de la secuencia vacía, que es un puntero válido con `length == 0`. Los valores válidos siempre están en un puntero no nulo, así que el indicador no colisiona con resultados.

**EN:** `NULL` distinguishes absent input and allocation failure from the empty sequence, which is a valid pointer with `length == 0`. Valid results always sit behind a non-null pointer, so the indicator never collides with a result.

---

## ✅ Cobertura de pruebas / Test coverage

Casos de la especificación → pruebas de `test/distributed_sort_test.c`. Todas las pruebas están en la suite `distributed_sort_test.c`, ejecutada por el runner `bin/run_tests`.

| Caso de la especificación / Specification case | Cubierto / Covered | Prueba / Test | Notas / Notes |
|---|:--:|---|---|
| `counting_sort` `[4, 2, 2, 8, 3, 3, 1]` → `[1, 2, 2, 3, 3, 4, 8]` | Sí / Yes | `counting_sort.should_sort_spec_cases` (L75–78) | — |
| `radix_sort` `[170, 45, 75, 90, 802, 24, 2, 66]` | Sí / Yes | `radix_sort.should_sort_spec_cases` (L87–91) | — |
| `shell_sort` `[12, 34, 54, 2, 3]` | Sí / Yes | `shell_sort.should_sort_spec_cases` (L112–115) | — |
| `counting_sort` `[0, 0, 1, 0]` | Sí / Yes | `counting_sort.should_sort_spec_cases` (L77) | — |
| `bucket_sort` `[8, 2, 4, 1]` | Sí / Yes | `bucket_sort.should_sort_spec_cases` (L93–97) | — |
| `bucket_sort` `[5, 5, 5, 5]` | Sí / Yes | `bucket_sort.should_sort_spec_cases` (L95) | — |
| `bucket_sort` `[2, 1, 0, 16]` | Sí / Yes | `bucket_sort.should_sort_spec_cases` (L96) | — |
| `bucket_sort`, `radix_sort` `[1000, 0, 10, 1000]` | Sí / Yes | `bucket_sort_radix_sort.should_sort_shared_duplicate_case` (L107–110) | Mismo caso en dos funciones / same case in two functions |
| `radix_sort` `[21, 12, 11]` | Sí / Yes | `radix_sort.should_sort_spec_cases` (L89) | — |
| `radix_sort` `[0, 0]` | Sí / Yes | `radix_sort.should_sort_spec_cases` (L90) | `max == 0`, sin pasadas / `max == 0`, no passes |
| `shell_sort` `[4, 0, 5, 1, 6, 2, 7, 3]` | Sí / Yes | `shell_sort.should_sort_spec_cases` (L114) | — |
| Todos: vacío `[]` y unitario `[5]` / All: empty `[]` and single `[5]` | Sí / Yes | `all_sorts.should_handle_empty_and_single_element` (L117–122) | Vacío como secuencia no nula con `length == 0` / Empty as non-null sequence with `length == 0` |
| Todos: `[3, 0, 3, 1]` → `[0, 1, 3, 3]` | Sí / Yes | `all_sorts.should_sort_mixed_duplicates` (L124–128) | — |
| Todos, si es representable: entrada ausente / All, if representable: absent input | Sí / Yes | `all_sorts.should_return_failure_indicator_for_absent_input` (L130–135) | Indicador `NULL` / `NULL` indicator |

**Pruebas adicionales en el mismo archivo / Additional tests in the same file:** `counting_sort.should_handle_common_cases` (L80–85), `bucket_sort.should_handle_common_cases` (L99–105): `[3, 0, 3, 1]`, `[0, 0]`, vacío, unitario y `NULL`.

**Correspondencia / Mapping:** 14 casos de la especificación → 10 pruebas Criterion. Cada prueba agrupa varias aserciones (`cr_assert_eq`, `cr_expect_eq`, `cr_expect_null`). Ningún caso queda omitido.

**ES:** Lo que las pruebas **no** observan: la estabilidad de Counting y de cada pasada LSD no es visible con enteros iguales; se justifica por la construcción del algoritmo (recorrido de derecha a izquierda). La rama de fallo por reserva no se ejercita con inyección de fallos. Las cotas de peor caso se justifican por el análisis, no por tiempos de ejecución.

**EN:** What the tests do **not** observe: stability of Counting and of each LSD pass is not visible with equal integers; it is justified by the algorithm's construction (right-to-left traversal). The allocation-failure branch is not exercised by fault injection. Worst-case bounds are justified by analysis, not by execution timings.

---

## ⚠️ Limitaciones conocidas / Known limitations

| Limitación / Limitation | Impacto / Impact | Alternativa o plan / Workaround or plan |
|---|---|---|
| Counting necesita memoria proporcional a `max + 1` | Un máximo grande (p. ej. cerca de `INT_MAX`) puede fallar la reserva o ser muy lento / A large maximum (e.g. near `INT_MAX`) can fail allocation or be very slow | Usar Radix o Bucket para rangos grandes; el coste es el de la referencia / Use Radix or Bucket for large ranges; the cost is the reference's |
| Los negativos no se validan | Entrada fuera del dominio común produce comportamiento no definido / Out-of-domain input causes undefined behaviour | Precondición documentada en la cabecera; sin validación por coste / Documented precondition in the header; not validated for cost reasons |
| Shell no es estable y Bucket no promete estabilidad | Los iguales pueden reordenarse; con enteros no es observable / Equal values may reorder; not observable with integers | Declarado en la especificación; no aplica a Counting ni a Radix / Stated in the specification; does not apply to Counting or Radix |

---

## 📝 Notas de implementación / Implementation Notes

**ES:** *Memoria y propiedad:* las funciones no reservan la secuencia de entrada. Counting, Radix y Bucket reservan buffers auxiliares con `calloc`/`malloc` y los liberan en todas las salidas, incluidas las de fallo. Antes de escribir en `arr->data`, cada función ya tiene sus reservas, de modo que un fallo deja la entrada intacta. *Aritmética:* todos los índices y contadores son `size_t`; las cuentas de tamaño se protegen con `SIZE_MAX / sizeof(...)` antes de reservar. *Recursión y TCO:* no hay recursión; los bucles son iterativos y no dependen de optimización de llamadas de cola. *Helpers internos:* `maximum`, `bucket_index`, `insertion_sort` y `counting_sort_by_digit` son `static`; no forman parte del contrato. *Pruebas:* cada caso copia su fixture a un arreglo local (`work[16]`), de modo que las entradas `const` de la especificación nunca se modifican. Criterion descubre los `Test` al enlazar el binario; `make test` falla si algún caso falla.

**EN:** *Memory and ownership:* the functions do not allocate the input sequence. Counting, Radix and Bucket allocate auxiliary buffers with `calloc`/`malloc` and free them on every exit path, including failure paths. Before writing to `arr->data`, each function already holds its allocations, so a failure leaves the input intact. *Arithmetic:* all indices and counters are `size_t`; size products are guarded with `SIZE_MAX / sizeof(...)` before allocating. *Recursion and TCO:* there is no recursion; loops are iterative and do not depend on tail-call optimisation. *Internal helpers:* `maximum`, `bucket_index`, `insertion_sort` and `counting_sort_by_digit` are `static` and are not part of the contract. *Tests:* each case copies its fixture into a local array (`work[16]`), so the specification's `const` inputs are never modified. Criterion discovers the `Test` blocks when the binary is linked; `make test` fails if any case fails.

---

## 🔍 Checklist de validación / Validation checklist

- [x] **ES:** La suite nativa se ejecutó y su salida real está copiada en este README. / **EN:** The native suite ran and its real output is copied in this README.
- [x] **ES:** _Algoritmos y operaciones_ incluye explicación teórica (idea, invariantes, terminación, coste) y ejemplo razonado para cada algoritmo. / **EN:** _Algorithms & Operations_ includes theoretical explanation (idea, invariants, termination, cost) and a worked example for each algorithm.
- [x] **ES:** Cada caso de la especificación tiene su fila en _Cobertura de pruebas_. / **EN:** Every specification case has its row in _Test coverage_.
- [x] **ES:** Cada desviación del pseudocódigo, representación y ubicación esperada está en _Adaptaciones idiomáticas_. / **EN:** Every deviation from the pseudocode, representation and expected location is in _Idiomatic adaptations_.
- [x] **ES:** Cada operación con fallo posible y coste/mutabilidad está en _Indicadores de fallo_ y _Algoritmos y operaciones_. / **EN:** Every fallible operation and its cost/mutability is in _Failure indicators_ and _Algorithms & Operations_.
- [x] **ES:** No hay rutas absolutas del autor, credenciales ni salidas inventadas. / **EN:** No author absolute paths, credentials, or invented outputs.
- [x] **ES:** Los enlaces relativos resuelven dentro del repositorio y el documento es bilingüe. / **EN:** Relative links resolve inside the repository and the document is bilingual.
- [x] **ES:** Ninguna sección repite en bloque lo que ya dice la especificación. / **EN:** No section copies the specification verbatim.

---

## 📚 Referencias / References

| Tipo / Kind | Referencia / Reference |
|---|---|
| Especificación / Specification | `docs/core/algorithms/09_Distributed_Sort.md` (monorepo) — ruta de texto: su página publicada aún no resuelve / text path: its published page does not resolve yet |
| Guía por familias / Family guide | `docs/implementations/09_Distributed_Sort.md` (monorepo) — variantes informativas / informational variants |
| Primera base del lenguaje / First language reference | `data_structures_basics` — [`README.md`](../data_structures_basics/README.md). Tomado: disposición `include/` + `src/` + `test/`, `Makefile` con `pkg-config` para Criterion, forma de las tablas de operaciones y de adaptaciones. No tomado: su sentinel `-1`, su `Node` y su ausencia de `run_tests`, que aquí se declara como desviación / Taken: `include/` + `src/` + `test/` layout, `Makefile` with `pkg-config` for Criterion, operations and adaptations table format. Not taken: its `-1` sentinel, its `Node` type, and its missing `run_tests`, declared here as a deviation |
| Segunda base del lenguaje / Second language reference | `numbers` — [`README.md`](../../foundations/numbers/README.md). Tomado: estructura de un README de módulo con nota de estilo C sobre TCO y tabla de pruebas por archivo. No tomado: la división por enfoque (recursivo, acumulador, iterativo), que la especificación no exige aquí / Taken: module README structure with a C note on TCO and per-file test table. Not taken: the split by approach (recursive, accumulator, iterative), which the specification does not require here |
| Guía de inicialización / Initialisation guide | `core/00_Project_Initialization_Guide.md` (monorepo) — comandos de andamiaje no ejecutados: el proyecto se creó a mano / scaffolding commands not run: the project was created by hand |
| Adaptaciones idiomáticas / Idiomatic adaptations | `docs/AGENT_Template.md` (monorepo) |
| Validación de la documentación / Documentation validation | `docs/WORKFLOW.md` (monorepo) |
| Documentación oficial / Official documentation | [Criterion](https://criterion.readthedocs.io/en/master/) — framework de pruebas / test framework |
