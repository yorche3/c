# Efficient Sort — C

Implementación de la especificación [08_Efficient_Sort](https://yorche3.github.io/programming_languages/core/algorithms/08_Efficient_Sort/) en **C99**, compilada con **GCC** y probada con **Criterion**.

Biblioteca con header público en `include/`, implementación en `src/` y pruebas unitarias con parameterized tests en `test/`. Implementa los cuatro algoritmos de ordenamiento eficiente: **Quick Sort**, **Merge Sort**, **Heap Sort** y **Red-Black Tree Sort** (árbol rojinegro balanceado LLRB 2-3 con contador de duplicados), junto con una superficie mínima de inspección (Vía B) para la verificación exhaustiva de invariantes.

Implementation of the [08_Efficient_Sort](https://yorche3.github.io/programming_languages/core/algorithms/08_Efficient_Sort/) specification in **C99**, compiled with **GCC** and tested with **Criterion**.

Library with public header in `include/`, implementation in `src/`, and parameterized unit tests in `test/`. Implements all four efficient sorting algorithms: **Quick Sort**, **Merge Sort**, **Heap Sort**, and **Red-Black Tree Sort** (LLRB 2-3 balanced red-black tree with duplicate counters), along with a minimal inspection surface (Path B) for exhaustive invariant verification.

---

## 📂 Archivos y estructura / Files & Structure

| Archivo / File | Propósito / Purpose |
|---|---|
| [`include/efficient_sort.h`](include/efficient_sort.h) | Header público — declara `IntSequence`, tipos opacos del árbol rojinegro, las 4 operaciones de ordenamiento y las ayudas de inspección / Public header — declares `IntSequence`, opaque red-black tree types, the 4 sorting operations, and inspection helpers |
| [`src/efficient_sort.c`](src/efficient_sort.c) | Implementación — Hoare quick sort, merge sort top-down, binary max-heap y LLRB 2-3 / Implementation — Hoare quick sort, top-down merge sort, flat binary max-heap, and LLRB 2-3 tree |
| [`test/efficient_sort_test.c`](test/efficient_sort_test.c) | Suite Criterion — 64 tests descubiertos y parametrizados que cubren orden, multiplicidad, ausencia, pasos de heap e invariantes LLRB tras cada inserción / Criterion suite — 64 parameterized and discovered tests covering ordering, multiplicity, absence, heap steps, and per-insertion LLRB invariants |
| [`Makefile`](Makefile) | Automatización de compilación y pruebas / Build and test automation |
| [`.gitignore`](.gitignore) | Ignora artefactos generados en `obj/` y `bin/` / Ignores generated build artifacts in `obj/` and `bin/` |

**Estructura de directorios / Directory structure:**

```text
efficient_sort/
├── include/
│   └── efficient_sort.h         # Header público — tipos y superficie de dominio e inspección
├── src/
│   └── efficient_sort.c         # Implementación de algoritmos y ADT LLRB
├── test/
│   └── efficient_sort_test.c    # Suite Criterion parametrizada (64 tests)
├── Makefile                     # Automatización con GCC y Criterion
├── .gitignore                   # Exclusión de obj/ y bin/
├── obj/                         # Objetos compilados (generado)
├── bin/                         # Binario ejecutable de tests (generado)
└── README.md                    # Este archivo
```

> **Nota de desviación / Deviation note:** La especificación propone `src/efficient_sort.c` + `test/efficient_sort_test.c` + `test/run_tests.ext`. Siguiendo las bases del lenguaje (`data_structures_basics` y `numbers`), esta implementación añade `include/efficient_sort.h` para el contrato público (convención idiomática de C) y omite `run_tests.ext` como script separado dado que Criterion descubre y ejecuta los tests automáticamente desde el binario `bin/run_tests`.
>
> **Deviation note:** The specification proposes `src/efficient_sort.c` + `test/efficient_sort_test.c` + `test/run_tests.ext`. Following the language references (`data_structures_basics` and `numbers`), this implementation adds `include/efficient_sort.h` for the public contract (C idiomatic convention) and omits a separate `run_tests.ext` script since Criterion discovers and runs tests automatically from the compiled binary `bin/run_tests`.

---

## 🛠️ Enfoque y construcción / Approach & Build

**ES:** Biblioteca en C99 estructurada mediante compilación modular (`include/`, `src/`, `test/`). La secuencia de enteros se modela mediante `IntSequence { int *values; size_t length; }`. Para Quick Sort y Heap Sort, se opera *in-place* sobre el buffer mutable existente devolviendo el mismo contenedor. Para Merge Sort y Red-Black Tree Sort, se asigna una nueva secuencia (`malloc`) cuya memoria es propiedad del llamador, dejando la entrada intacta. El árbol rojinegro sigue el modelo LLRB 2-3 de Sedgewick con contadores de multiplicidad para claves repetidas. La observabilidad se resuelve mediante la Vía B (superficie mínima de inspección con helpers de paso e inspectores de solo lectura), permitiendo que la suite en `test/` verifique directamente las invariantes matemáticas sin usar booleanos opacos en `src/`.

**EN:** C99 library structured using modular compilation (`include/`, `src/`, `test/`). Integer sequences are modeled via `IntSequence { int *values; size_t length; }`. For Quick Sort and Heap Sort, sorting is performed *in-place* on the existing mutable buffer returning the same container. For Merge Sort and Red-Black Tree Sort, a new sequence is allocated (`malloc`) owned by the caller, preserving the input unmodified. The red-black tree implements Sedgewick's LLRB 2-3 model with duplicate counters for repeated keys. Observability is achieved via Path B (minimal inspection surface with step helpers and read-only inspectors), enabling the test suite in `test/` to verify mathematical invariants directly without opaque booleans in `src/`.

---

## 📄 Configuración clave / Key Configuration

### `include/efficient_sort.h` — Contrato público / Public contract

```c
typedef struct {
    int *values;
    size_t length;
} IntSequence;

typedef struct RedBlackNode RedBlackNode;
typedef struct RedBlackTree RedBlackTree;

IntSequence *quick_sort(IntSequence *arr);
IntSequence *merge_sort(const IntSequence *arr);
IntSequence *heap_sort(IntSequence *arr);
IntSequence *red_black_tree_sort(const IntSequence *arr);
```

### `Makefile`

| Variable | Valor |
|---|---|
| `CC` | `cc` (o `gcc`) |
| `CFLAGS` | `-Wall -Wextra -std=c99 -Iinclude -pthread -DBXF_STATIC_LIB=1` |
| `LDFLAGS` | `-lcriterion` |
| `TEST_BIN` | `bin/run_tests` |

---

## 🚀 Compilación y ejecución / Build & Run

```bash
make clean
make test
```

**Salida real / Actual output:**

```text
rm -rf obj bin
mkdir -p obj
cc -Wall -Wextra -std=c99 -Iinclude -pthread -DBXF_STATIC_LIB=1  -c -o obj/src_efficient_sort.o src/efficient_sort.c
cc -Wall -Wextra -std=c99 -Iinclude -pthread -DBXF_STATIC_LIB=1  -c -o obj/test_efficient_sort_test.o test/efficient_sort_test.c
mkdir -p bin
cc -Wall -Wextra -std=c99 -Iinclude -o bin/run_tests obj/src_efficient_sort.o obj/test_efficient_sort_test.o -lcriterion 
./bin/run_tests
[====] Synthesis: Tested: 64 | Passing: 64 | Failing: 0 | Crashing: 0 
```

> **ES:** La compilación con `-Wall -Wextra -std=c99` no emite warnings ni errores.
> **EN:** Compilation under `-Wall -Wextra -std=c99` emits no warnings or errors.

---

## 🧠 Algoritmos y operaciones / Algorithms & Operations

| Operación / Operation | Entrada → salida / Input → output | Complejidad / Complexity | Notas / Notes |
|---|---|---|---|
| `quick_sort(arr)` | `IntSequence* → IntSequence*` | $O(n \log n)$ prom., $O(n^2)$ peor; espacio $O(\log n)$ | Partición Hoare con pivote central; recursión sobre la partición menor e iteración sobre la mayor; muta *in-place* / Hoare partition with middle pivot; recurse on smaller partition and iterate on larger; *in-place* mutation |
| `merge_sort(arr)` | `const IntSequence* → IntSequence*` | $O(n \log n)$ todos los casos; espacio $O(n)$ | Top-down recursivo; buffer temporal auxiliar; preserva entrada y orden relativo de iguales (estable); devuelve nueva secuencia / Top-down recursive; auxiliary buffer; preserves input and stability; returns new sequence |
| `heap_sort(arr)` | `IntSequence* → IntSequence*` | $O(n \log n)$ peor; espacio $O(1)$ | Construcción bottom-up $O(n)$ con `sift_down`; extracciones sucesivas hacia el sufijo ordenado; muta *in-place* / Bottom-up build $O(n)$ with `sift_down`; successive extractions to sorted suffix; *in-place* mutation |
| `red_black_tree_sort(arr)` | `const IntSequence* → IntSequence*` | $O(n \log(d + 1))$ constr., $\Theta(n)$ emisión; espacio $O(n)$ | Inserción en LLRB 2-3 con contador de duplicados; emisión in-order preasignada; preserva entrada; devuelve nueva secuencia / LLRB 2-3 insertion with duplicate counts; preallocated in-order emission; preserves input; returns new sequence |
| `heap_build(arr)` | `IntSequence* → IntSequence*` | $O(n)$ tiempo, $O(1)$ espacio | Helper Vía B: construye max-heap plano in-place desde $\lfloor n/2 \rfloor - 1$ hasta 0 / Path B helper: builds flat max-heap in-place from $\lfloor n/2 \rfloor - 1$ down to 0 |
| `sift_down(arr, n, root)` | `(IntSequence*, size_t, size_t) → IntSequence*` | $O(\log n)$ tiempo, $O(1)$ espacio | Helper Vía B: hunde `root` en un heap de tamaño `n`; valida límites antes de mutar / Path B helper: sinks `root` in heap of size `n`; validates bounds before mutation |
| `rb_empty()` | `void → RedBlackTree*` | $O(1)$ | Helper Vía B: asigna un árbol vacío con raíz `NULL` / Path B helper: allocates an empty tree with `NULL` root |
| `rb_insert(tree, value)` | `(RedBlackTree*, int) → RedBlackTree*` | $O(\log(d + 1))$ tiempo | Helper Vía B: inserción completa LLRB; repara balance y ennegrece la raíz / Path B helper: complete LLRB insertion; repairs balance and blackens root |
| `rb_to_sequence(tree)` | `const RedBlackTree* → IntSequence*` | $\Theta(n)$ tiempo, $O(n)$ espacio | Helper Vía B: recorre in-order emitiendo cada clave según su contador en un buffer continuo / Path B helper: in-order traversal emitting each key by its count into contiguous buffer |
| `rb_free(tree)` | `RedBlackTree* → void` | $O(d)$ tiempo | Libera todos los nodos y la estructura contenedora; seguro con `NULL` / Frees all nodes and container struct; safe with `NULL` |

### Fundamento teórico y ejemplos razonados / Theoretical foundation & worked examples

#### 1. Quick Sort: Partición Hoare y recursión acotada / Hoare partition and bounded recursion
- **Idea e invariante:** Se elige el valor en el índice central `pivot = arr[low + (high - low)/2]`. La partición mantiene punteros convergentes $i$ y $j$. Al cruzar $i \ge j$, se devuelve el índice de frontera $j$ tal que todo elemento en $[low, j]$ es $\le pivot$ y todo elemento en $[j + 1, high]$ es $\ge pivot$. Para garantizar una profundidad de pila acotada en $O(\log n)$ en el peor caso, la función `quick_help` recurre únicamente sobre el subsegmento de menor longitud e itera sobre el mayor mediante un bucle `while`.
- **Ejemplo razonado:** Para `[2, 3, 1]` con $low=0, high=2$: pivote central `arr[1] = 3`. El puntero $i$ se detiene en 1 (`arr[1] >= 3`), mientras $j$ desciende hasta 2 (`arr[2] = 1 <= 3`). Se intercambian `arr[1]` y `arr[2]`, quedando `[2, 1, 3]`. Al avanzar, los índices se cruzan devolviendo $j = 1$. Se ordenan recursivamente `[2, 1]` e iterativamente `[3]`, alcanzando `[1, 2, 3]`.

#### 2. Merge Sort: Fusión ordenada y estabilidad / Ordered merge and stability
- **Idea e invariante:** Divide la secuencia a la mitad hasta alcanzar subarreglos trivialmente ordenados de tamaño $\le 1$. La operación `merge_runs` combina dos mitades ordenadas adyacentes en un buffer auxiliar. La invariante de fusión asegura que en cada paso se selecciona la menor cabeza de los dos recorridos; ante igualdad de valores (`arr[i] <= arr[j]`), se selecciona la cabeza izquierda, garantizando estabilidad. Luego se copia el tramo fusionado de vuelta al arreglo.
- **Ejemplo razonado:** `[4, 1, 3, 2]` se divide en `[4, 1]` y `[3, 2]`. Tras resolver las llamadas base, se obtienen los bloques ordenados `[1, 4]` y `[2, 3]`. La fusión compara cabezas: $1 \le 2$ (elige 1), $4 > 2$ (elige 2), $4 > 3$ (elige 3) y finalmente el residuo 4, produciendo `[1, 2, 3, 4]`.

#### 3. Heap Sort: Max-heap plano y extracción sucesiva / Flat max-heap and successive extraction
- **Idea e invariante:** Modela un árbol binario completo implícito sobre el arreglo continuo, donde los hijos de $i$ son $2i + 1$ y $2i + 2$. La invariante de max-heap establece que para todo nodo $i$, `arr[i] >= arr[hijos]`. La construcción bottom-up con `sift_down` desde $\lfloor n/2 \rfloor - 1$ hasta 0 toma tiempo $O(n)$ porque la mayoría de nodos residen cerca de las hojas. La fase de extracción intercambia la raíz (máximo global del prefijo) con el último elemento del heap activo $[0, end)$ y aplica `sift_down` sobre la nueva raíz. Mantiene la invariante: «prefijo $[0, end)$ es max-heap, sufijo $[end, n)$ está ordenado en orden ascendente y todo elemento del prefijo es menor o igual que cualquier elemento del sufijo».
- **Ejemplo razonado:** Entrada `[2, 1, 3]`: `heap_build` evalúa el padre en índice 0; su hijo derecho `arr[2]=3` es mayor que `arr[0]=2`, intercambiando y formando el heap `[3, 1, 2]`. Se extrae la raíz intercambiando 3 con `arr[2]`: arreglo `[2, 1 | 3]`. `sift_down(arr, 2, 0)` hunde el 2 sobre el 1, dejando `[2, 1 | 3]`. La siguiente extracción intercambia `arr[0]` con `arr[1]`, quedando `[1, 2, 3]`.

#### 4. Red-Black Tree Sort: Árbol LLRB 2-3 con contadores / LLRB 2-3 tree with counters
- **Idea e invariante:** Árbol binario de búsqueda donde cada nodo almacena `key`, `count` de repeticiones, `color` (enlace entrante rojo o negro), `left` y `right`. En LLRB 2-3, los enlaces rojos representan agrupaciones lógicas de nodos 2-3 inclinadas estrictamente a la izquierda. Invariantes: (1) todo enlace derecho es negro (`!is_red(node->right)`); (2) no hay dos enlaces rojos consecutivos (`!(is_red(node->left) && is_red(node->left->left))`); (3) todos los caminos a hojas nulas contienen idéntica cantidad de enlaces negros; (4) la raíz es negra. Claves duplicadas incrementan `count` sin crear nuevos nodos. El recorrido in-order emite cada clave `count` veces en un arreglo continuo preasignado de tamaño $\sum count$ en tiempo $\Theta(n)$.
- **Ejemplo razonado:** Inserción de `1` crea nodo negro raíz 1. Inserción de `2` se coloca como hijo derecho rojo de 1; la rotación izquierda transforma 2 en raíz y 1 en hijo izquierdo rojo. Inserción de `3` se coloca a la derecha de 2 como enlace rojo; el cambio de colores (`flip_colors`) convierte ambos hijos en negros y ennegrece la raíz 2, obteniendo un árbol perfectamente balanceado.

---

## 🧩 Decisiones de diseño / Design decisions

| Decisión / Decision | Alternativa considerada / Alternative | Razón / Reason |
|---|---|---|
| Representación de secuencias con struct `IntSequence { int *values; size_t length; }` | Pasar pares de argumentos `int *arr, size_t length` sueltos | Encapsula la longitud y los datos en un solo puntero manejable; permite retornar `NULL` unívocamente como indicador de entrada ausente (`absent`) |
| Recursión sobre el lado menor e iteración en el mayor en Quick Sort | Recursión directa en ambas particiones | Acota el consumo de memoria en la pila de ejecución a $O(\log n)$ en el peor caso, previniendo desbordamientos de pila ante particiones desbalanceadas |
| LLRB 2-3 con reserva anticipada de nodo (`fresh`) en inserción | Asignación directa con `malloc` dentro de la recursión | Si `malloc` falla, no se altera la estructura del árbol preexistente; ante claves duplicadas se libera el nodo anticipado y se incrementa el contador |
| Observabilidad Vía B (superficie mínima de inspección en header) | Pruebas internas incluyendo el `.c` (Vía A) o función opaca `bool rb_is_valid()` | Separa limpiamente la unidad de compilación pública de los tests; la lógica de verificación de invariantes reside exclusivamente en `test/` inspeccionando nodos, colores y contadores |
| Preasignación exacta de memoria en `rb_to_sequence` sumando contadores | Reasignación dinámica incremental con `realloc` | Garantiza emisión in-order en tiempo estrictamente lineal $\Theta(n)$ con una única asignación contigua |

---

## 🔀 Adaptaciones idiomáticas / Idiomatic adaptations

| Especificación / Specification | Adaptación / Adaptation | Justificación / Justification |
|---|---|---|
| Entrada ausente `absent` como valor conceptual | Puntero `NULL` (`IntSequence *arr == NULL`) | C no posee tipos algebraicos nativos ni `Option`/`Maybe` en Fase 1; el puntero nulo a la estructura representa fielmente la ausencia conceptual |
| Secuencia vacía `[]` presente | Estructura con `length == 0` y `values == NULL` asignada o en stack | Distingue unívocamente la secuencia vacía válida de la ausencia (`NULL`), permitiendo evaluar la propiedad y el contenedor |
| Quick y Heap ordenan *in-place* y devuelven la secuencia | Modifican `arr->values` directamente y devuelven el puntero `arr` | Comportamiento esperado en lenguajes imperativos con memoria mutable (V1), conservando la identidad del contenedor |
| Merge y Rojo-Negro devuelven nueva secuencia | Asignan un nuevo `IntSequence` y buffer `values` con `malloc` | Cumple el contrato de no mutar la entrada; la liberación de la nueva estructura corresponde al llamador mediante `free` |
| Separación física del contrato en `include/` | Archivo `include/efficient_sort.h` además de `src/efficient_sort.c` | Convención estándar en C para declarar tipos públicos, funciones y superficie de prueba sin exponer la implementación |

---

## 🚨 Indicadores de fallo / Failure indicators

| Operación / Operation | Situación de fallo / Failure situation | Indicador / Indicator | Ejemplo / Example |
|---|---|---|---|
| `quick_sort(arr)` | Entrada ausente (`arr == NULL`) | `NULL` | `quick_sort(NULL)` → `NULL` |
| `merge_sort(arr)` | Entrada ausente (`arr == NULL`) o fallo de asignación (`malloc`) | `NULL` | `merge_sort(NULL)` → `NULL` |
| `heap_sort(arr)` | Entrada ausente (`arr == NULL`) | `NULL` | `heap_sort(NULL)` → `NULL` |
| `red_black_tree_sort(arr)` | Entrada ausente (`arr == NULL`) o fallo de asignación (`malloc`) | `NULL` | `red_black_tree_sort(NULL)` → `NULL` |
| `heap_build(arr)` | Entrada ausente (`arr == NULL`) | `NULL` | `heap_build(NULL)` → `NULL` |
| `sift_down(arr, n, root)` | `arr == NULL`, `n == 0`, `n > arr->length` o `root >= n` | `NULL` (sin mutación del arreglo) | `sift_down(&arr, 4, 0)` con `arr.length=3` → `NULL` |
| `rb_empty()` | Fallo de asignación en `malloc` | `NULL` | Memoria agotada → `NULL` |
| `rb_insert(tree, value)` | `tree == NULL` o fallo de asignación en `malloc` | `NULL` | `rb_insert(NULL, 10)` → `NULL` |
| `rb_to_sequence(tree)` | `tree == NULL` o fallo de asignación en `malloc` | `NULL` | `rb_to_sequence(NULL)` → `NULL` |
| Inspectores `rb_root`, `rb_left`, `rb_right` | Árbol o nodo nulo / ausencia de hijo | `NULL` | `rb_root(NULL)` → `NULL`, `rb_left(hoja)` → `NULL` |

---

## ✅ Cobertura de pruebas / Test coverage

| Caso de la especificación / Specification case | Cubierto / Covered | Prueba / Test | Notas / Notes |
|---|---|:--:|---|
| Secuencia desordenada / Unordered sequence (`[12, 11, 13, 5, 6, 7]`) | Sí | `case_is_sorted` (Quick, Heap, Merge, Red-Black) | Longitud 6; verifica orden, frecuencias y mutabilidad/propiedad |
| Secuencia con duplicados / Sequence with duplicates (`[4, 10, 3, 5, 1, 4]`) | Sí | `case_is_sorted` (Quick, Heap, Merge, Red-Black) | Claves repetidas; comprueba conteo y preservación de multiplicidad |
| Todos iguales / All equal (`[5, 5, 5]`) | Sí | `case_is_sorted` (Quick, Heap, Merge, Red-Black) | Particiones con valores idénticos y árbol con clave única de `count=3` |
| Ascendente / Ascending (`[1, 2, 3, 4, 5]`) | Sí | `case_is_sorted` (Quick, Heap, Merge, Red-Black) | Entrada ordenada; rotaciones izquierdas sucesivas en LLRB |
| Secuencia ordenada inversamente / Reverse-ordered (`[9, 8, 7, 6, 5, 4]`) | Sí | `case_is_sorted` (Quick, Heap, Merge, Red-Black) | Peor caso clásico de partición; rotaciones derechas en LLRB |
| Secuencia de tamaño impar y par / Odd and even (`[3, 1, 2]`, `[4, 2, 1, 3]`) | Sí | `case_is_sorted` (Quick, Heap, Merge, Red-Black) | Evalúa ramas pares e impares en división y árbol binario |
| Secuencia con negativos / Sequence with negatives (`[0, -5, 7, -2, 3]`) | Sí | `case_is_sorted` (Quick, Heap, Merge, Red-Black) | Comparación con signo: $-5 < -2 < 0 < 3 < 7$ |
| Dos elementos / Two elements (`[2, 1]`, `[1, 2]`, `[1, 1]`) | Sí | `case_is_sorted` (Quick, Heap, Merge, Red-Black) | Pares invertidos, ordenados e iguales |
| Negativos repetidos / Repeated negatives (`[-1, 0, -1]`) | Sí | `case_is_sorted` (Quick, Heap, Merge, Red-Black) | Multiplicidad de valores negativos |
| Un solo elemento y vacía / Single element and empty (`[1]`, `[]`) | Sí | `case_is_sorted` (Quick, Heap, Merge, Red-Black) | Casos base; contenedor independiente devuelto para vacía en Merge/RB |
| Entrada ausente / Absent input (`absent` vs `[]`, `[0]`, `[-1]`) | Sí | `efficient_sort_absent` (4 tests de algoritmos + helpers) | `NULL` devuelve `NULL`; distingue de secuencias presentes `[]`, `[0]` y `[-1]` |
| Límites inválidos en helpers / Helper boundary validation | Sí | `sift_down_should_reject_invalid_bounds_without_mutation`, `rb_helpers_should_reject_absent_tree` | Rechazo seguro sin mutación ante índices fuera de rango o árboles `NULL` |
| Invariantes de Heap en construcción y extracción | Sí | `efficient_sort_heap_steps::build_and_extract` (7 casos) | Verifica padre $\ge$ hijos tras build y cada extracción, y prefijo $\le$ sufijo ordenado |
| Invariantes LLRB tras cada inserción completa | Sí | `efficient_sort_tree::invariants_after_each_insertion` (6 casos) | Verifica orden ABB con límites de ancestros, raíz negra, sin rojo-rojo, sin rojo derecho, igual altura negra y $\sum count == n$ |
| Árbol vacío emite secuencia vacía presente | Sí | `rb_to_sequence_should_return_present_empty_for_empty_tree` | Emite `length == 0` y `values == NULL`, no `NULL` |
| Rotaciones y colores LLRB específicos | Sí | `should_rotate_left_for_ascending_pair`, `should_rotate_right_and_flip_colors_for_descending_triple`, `should_apply_combined_rotations_for_zigzag_triple` | Verifica rotación izquierda en `[1, 2]`, rotación derecha y colores en `[3, 2, 1]`, y zigzag en `[3, 1, 2]` |

**Total: 64 tests ejecutados en la suite nativa de Criterion — 100% de casos cubiertos — 0 omitidos.**

---

## ⚠️ Limitaciones conocidas / Known limitations

| Limitación / Limitation | Impacto / Impact | Alternativa o plan / Workaround or plan |
|---|---|---|
| Rango de enteros acotado a `int` nativo | Posible desbordamiento si se usaran diferencias directas `a - b` | Se utilizan estrictamente operadores de comparación (`<`, `>`, `==`) para evitar desbordamiento aritmético |
| Manejo de memoria dinámica manual en C | Si `malloc` falla por agotamiento de heap en el sistema, las operaciones devuelven `NULL` | El contrato del módulo propaga `NULL` limpiamente liberando cualquier reserva parcial; los llamadores deben verificar el valor devuelto |
| Quick Sort no es estable | Elementos con claves iguales pueden cambiar su orden relativo original | Es una propiedad inherente a la partición de Hoare; si se requiere estabilidad se debe optar por `merge_sort` |

---

## 📝 Notas de implementación / Implementation Notes

### 🌳 Árbol Rojo-Negro LLRB 2-3 propio
La estructura `RedBlackNode` se define internamente en `src/efficient_sort.c` con los campos `key`, `count`, `color` (`RED`/`BLACK`), `left` y `right`. No se utilizan librerías externas ni estructuras previas del módulo 07. La inserción mantiene enlaces rojos exclusivamente hacia la izquierda (`rotate_left`), resuelve enlaces rojos dobles (`rotate_right`) y divide nodos 2-3 temporales de 3 claves mediante `flip_colors`. La función `rb_insert` garantiza que la raíz resultante sea ennegrecida.

### 🛡️ Superficie de prueba (Vía B) y verificación de invariantes
Para satisfacer la observabilidad estricta sin romper la encapsulación, el header declara funciones de paso e inspectores de solo lectura (`rb_root`, `rb_key`, `rb_count`, `rb_is_red`, `rb_left`, `rb_right`). La lógica de verificación de invariantes reside enteramente en `test/efficient_sort_test.c`:
- **Heap:** Comprueba `arr[i] >= arr[2i + 1]` y `arr[i] >= arr[2i + 2]` tras construir y tras cada extracción individual, validando que el prefijo sea menor o igual que cada elemento del sufijo ya ordenado.
- **LLRB:** Comprueba mediante `check_node` con límites ancestros `(low, high)` que se conserve el orden estricto de búsqueda, que ningún nodo rojo tenga hijo rojo, que ningún nodo tenga enlace rojo a la derecha, que la altura negra sea exactamente igual en ambos subárboles y que la suma de contadores equivalga exactamente al número de elementos insertados.

### 💾 Gestión de memoria y propiedad
- `quick_sort` y `heap_sort` operan sobre el buffer provisto por el llamador y devuelven el mismo puntero `IntSequence *`.
- `merge_sort` y `red_black_tree_sort` asignan un nuevo struct `IntSequence` y un nuevo buffer continuo `values` para los resultados (incluso para secuencias de 1 elemento), cuya liberación es responsabilidad del llamador mediante `free(result->values)` y `free(result)`.
- `rb_to_sequence` para un árbol vacío devuelve una secuencia presente válida (`length == 0`, `values == NULL`), garantizando su distinción frente a `NULL`.

---

## 🔍 Checklist de validación / Validation checklist

- [x] **ES:** La suite nativa se ejecutó y su salida real está copiada en este README. / **EN:** The native suite ran and its real output is copied in this README.
- [x] **ES:** _Algoritmos y operaciones_ incluye explicación teórica (idea, invariantes, terminación, coste) y ejemplo razonado cuando el módulo pertenece a Core. / **EN:** _Algorithms & Operations_ includes theoretical explanation (idea, invariants, termination, cost) and a worked example for Core modules.
- [x] **ES:** Cada caso de la especificación tiene su fila en _Cobertura de pruebas_ (o `Omitido` con razón). / **EN:** Every specification case has its row in _Test coverage_ (or `Omitted` with a reason).
- [x] **ES:** Cada desviación del pseudocódigo, representación (incluyendo `Option`/`Maybe` por restricción para `absent`) o ubicación esperada está en _Adaptaciones idiomáticas_. / **EN:** Every deviation from pseudocode, representation (including `Option`/`Maybe` by restriction for `absent`), or expected location is in _Idiomatic adaptations_.
- [x] **ES:** Cada operación con fallo posible y coste real/mutabilidad está en _Indicadores de fallo_ y _Algoritmos y operaciones_. / **EN:** Every fallible operation and actual cost/mutability is in _Failure indicators_ and _Algorithms & Operations_.
- [x] **ES:** No hay rutas absolutas del autor, credenciales ni salidas inventadas. / **EN:** No author absolute paths, credentials, or invented outputs.
- [x] **ES:** Los enlaces relativos resuelven dentro del repositorio y el documento es bilingüe. / **EN:** Relative links resolve inside the repository and the document is bilingual.
- [x] **ES:** Ninguna sección repite en bloque lo que ya dice la especificación. / **EN:** No section copies the specification verbatim.

---

## 📚 Referencias / References

| Tipo / Kind | Referencia / Reference |
|---|---|
| Especificación / Specification | [`08_Efficient_Sort.md`](../../../../../docs/core/algorithms/08_Efficient_Sort.md) |
| Guía por familias / Family guide | [`08_Efficient_Sort.md`](../../../../../docs/implementations/08_Efficient_Sort.md) |
| Primera base del lenguaje / First language reference | `data_structures_basics` — [`c/core/algorithms/data_structures_basics/`](../data_structures_basics/README.md) |
| Segunda base del lenguaje / Second language reference | `numbers` — [`c/core/foundations/numbers/`](../../foundations/numbers/README.md) |
| Guía de inicialización / Initialisation guide | [`core/00_Project_Initialization_Guide.md`](../../../../../docs/core/00_Project_Initialization_Guide.md) |
| Adaptaciones idiomáticas / Idiomatic adaptations | [`AGENT_Template.md`](../../../../../docs/AGENT_Template.md) |
| Validación de la documentación / Documentation validation | [`WORKFLOW.md`](../../../../../docs/WORKFLOW.md) |
| Documentación oficial del lenguaje / Language official docs | [gcc.gnu.org](https://gcc.gnu.org/onlinedocs/) · [criterion-test.readthedocs.io](https://criterion-test.readthedocs.io/en/latest/) |

---

*[← Volver a Algoritmos Puros](../README.md) | [↑ Volver a Core](../../README.md)*

*🌐 [github.com/yorche3/programming_languages](https://github.com/yorche3/programming_languages) · [GitHub Pages](https://yorche3.github.io/programming_languages/)*
