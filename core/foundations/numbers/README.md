# Numbers — C

Implementación de la especificación [04_Numbers](https://yorche3.github.io/programming_languages/core/foundations/04_Numbers/) en **C99**, compilada con **GCC** y probada con **Criterion**.

Tres enfoques de implementación para los mismos 5 algoritmos: **recursivo directo**, **recursivo con acumulador** e **iterativo**.

> **ES:** El estándar C no garantiza optimización de llamadas de cola (TCO).
> Las funciones con acumulador (`_acc`) muestran además el uso de ayudas internas.
> **EN:** The C standard does not guarantee tail-call optimization (TCO).
> Accumulator functions (`_acc`) also demonstrate internal helpers.

---

## 📂 Archivos y estructura / Files & Structure

### Raíz del proyecto / Project root

| Archivo | Propósito |
|---------|-----------|
| [`include/numbers.h`](include/numbers.h) | Header — declara las 15 funciones públicas (5 algoritmos × 3 enfoques). |
| [`src/numbers.c`](src/numbers.c) | Implementación — 15 funciones más 4 helpers internos (`static`). |
| [`Makefile`](Makefile) | Automatización de compilación y tests. |
| [`.gitignore`](.gitignore) | Ignora `obj/`, `bin/` y archivos objeto. |

### Pruebas / Tests (`test/`)

| Archivo | Propósito |
|---------|-----------|
| `test/numbers_rec_test.c` | 5 tests para el enfoque recursivo directo |
| `test/numbers_ite_test.c` | 5 tests para el enfoque iterativo |

**Estructura de directorios esperada:**

```text
numbers/
├── include/
│   └── numbers.h                # Header — 15 funciones públicas
├── src/
│   └── numbers.c                # Implementación — 15 funciones + 4 helpers static
├── test/
│   ├── numbers_rec_test.c       # Tests recursivos (5)
│   └── numbers_ite_test.c       # Tests iterativos (5)
├── Makefile                     # Automatización de compilación
├── .gitignore                   # Ignora obj/, bin/
├── obj/                         # Objetos compilados (generado)
├── bin/                         # Ejecutable de tests (generado)
└── README.md                    # Este archivo
```

---

## 🛠️ Enfoque y construcción / Approach & Build

**ES:** Sigue el mismo patrón que [`calculator`](../unit_test/calculator/): un header público, una implementación y tests en `test/` descubiertos automáticamente por Criterion.

Las 15 funciones se organizan en 3 grupos por enfoque:

| Enfoque | Prefijo | Ejemplo |
|---------|---------|--------|
| Recursivo directo | `_rec` | `fibonacci_rec(n)` |
| Recursivo con acumulador | `_acc` | `fibonacci_acc(n)` |
| Iterativo | `_iter` | `fibonacci_iter(n)` |

**EN:** Follows the same pattern as [`calculator`](../unit_test/calculator/): a public header, an implementation, and tests in `test/` automatically discovered by Criterion.

The 15 functions are organized into 3 groups by approach:

| Approach | Prefix | Example |
|----------|--------|--------|
| Direct recursion | `_rec` | `fibonacci_rec(n)` |
| Accumulator recursion | `_acc` | `fibonacci_acc(n)` |
| Iterative | `_iter` | `fibonacci_iter(n)` |

---

## 📄 Archivos de configuración clave / Key Configuration Files

### `include/numbers.h` — Header público

**ES:** Declara las 15 funciones. Los helpers (`_help`) no aparecen aquí porque son `static` en `numbers.c`.

**EN:** Declares the 15 public functions. Helpers (`_help`) are not here because they are `static` in `numbers.c`.

```c
#ifndef NUMBERS_ITERATIVE_H
#define NUMBERS_ITERATIVE_H

int sum_of_first_n_rec(int n);
int factorial_rec(int n);
int fibonacci_rec(int n);
int greatest_common_divisor_rec(int a, int b);
int least_common_multiple_rec(int a, int b);

int sum_of_first_n_acc(int n);
int factorial_acc(int n);
int fibonacci_acc(int n);
int greatest_common_divisor_acc(int a, int b);
int least_common_multiple_acc(int a, int b);

int sum_of_first_n_iter(int n);
int factorial_iter(int n);
int fibonacci_iter(int n);
int greatest_common_divisor_iter(int a, int b);
int least_common_multiple_iter(int a, int b);

#endif // NUMBERS_ITERATIVE_H
```

### `src/numbers.c` — Implementación

**ES:** Cada algoritmo tiene 3 implementaciones. Los helpers `_help` son `static` (visibles solo en esta unidad de compilación). Por ejemplo, `fibonacci`:

**EN:** Each algorithm has 3 implementations. `_help` helpers are `static` (visible only in this compilation unit). For example, `fibonacci`:

```c
// Enfoque recursivo directo / Direct recursion
int fibonacci_rec(int n) {
    if (n <= 1) {
        return n;
    }
    return fibonacci_rec(n - 1) + fibonacci_rec(n - 2);
}

// Helper interno con acumulador (static, no está en el header)
// Internal accumulator helper (static, not in the header)
static int fibonacci_acc_help(int n, int a, int b) {
    if (n == 0) {
        return a;
    }
    return fibonacci_acc_help(n - 1, b, a + b);
}

// Enfoque con acumulador / Accumulator recursion
int fibonacci_acc(int n) {
    return fibonacci_acc_help(n, 0, 1);
}

// Enfoque iterativo / Iterative
int fibonacci_iter(int n) {
    if (n <= 1) {
        return n;
    }
    int a = 0, b = 1, c;
    for (int i = 2; i <= n; i++) {
        c = a + b;
        a = b;
        b = c;
    }
    return b;
}
```

> **ES:** Los 4 helpers (`sum_of_first_n_acc_help`, `factorial_acc_help`, `fibonacci_acc_help`, `greatest_common_divisor_acc_help`) son `static` porque:
> - No necesitan ser visibles fuera de `numbers.c`.
> - Son detalles internos de las funciones `_acc` que los llaman.
> - En C, `static` en una función limita su alcance al archivo actual.
>
> **EN:** The 4 helpers (`sum_of_first_n_acc_help`, `factorial_acc_help`, `fibonacci_acc_help`, `greatest_common_divisor_acc_help`) are `static` because:
> - They don't need to be visible outside `numbers.c`.
> - They are internal details of the `_acc` functions that call them.
> - In C, `static` on a function limits its scope to the current file.

### `test/numbers_rec_test.c` — Pruebas recursivas

**ES:** Cada grupo `Test(numbers_rec, ...)` contiene aserciones con `cr_expect_eq`.

**EN:** Each `Test(numbers_rec, ...)` group contains assertions with `cr_expect_eq`.

```c
#include <criterion/criterion.h>
#include "../include/numbers.h"

Test(numbers_rec, sum_of_first_n_rec) {
    cr_expect_eq(sum_of_first_n_rec(0), 0);
    cr_expect_eq(sum_of_first_n_rec(3), 6);
}

Test(numbers_rec, fibonacci_rec) {
    cr_expect_eq(fibonacci_rec(0), 0);
    cr_expect_eq(fibonacci_rec(1), 1);
    cr_expect_eq(fibonacci_rec(6), 8);
}
```

### `test/numbers_ite_test.c` — Pruebas iterativas

**ES:** Misma estructura que las recursivas, pero probando las funciones `_iter`.

**EN:** Same structure as the recursive ones, but testing the `_iter` functions.

```c
#include <criterion/criterion.h>
#include "../include/numbers.h"

Test(numbers_ite, sum_of_first_n_iter) {
    cr_expect_eq(sum_of_first_n_iter(0), 0);
    cr_expect_eq(sum_of_first_n_iter(3), 6);
}

Test(numbers_ite, fibonacci_iter) {
    cr_expect_eq(fibonacci_iter(0), 0);
    cr_expect_eq(fibonacci_iter(1), 1);
    cr_expect_eq(fibonacci_iter(6), 8);
}
```

---

## 🚀 Compilación y ejecución / Build & Run

### Requisito: Tener GCC, make y Criterion instalados

```bash
# Linux (Debian/Ubuntu)
sudo apt install gcc make libcriterion-dev
```

### Ejecutar pruebas unitarias

```bash
make test    # Compila y ejecuta tests (10 tests)
make clean   # Limpia obj/ y bin/
```

**Salida real / Actual output** (`make test`):

```text
./bin/run_tests
[====] Synthesis: Tested: 10 | Passing: 10 | Failing: 0 | Crashing: 0
```

> **ES:** Hay 10 tests en total (5 recursivos + 5 iterativos). Ninguno llama a
> las funciones `_acc`; probar otra variante no prueba automáticamente esta.
> **EN:** There are 10 tests total (5 recursive + 5 iterative). None calls the
> `_acc` functions; testing another variant does not automatically test these.

---

---

## 🧠 Algoritmos y operaciones / Algorithms & Operations

### 3 enfoques × 5 algoritmos = 15 funciones / 10 tests

| Algoritmo | Casos de prueba | `_rec` | `_acc` | `_iter` |
|-----------|----------------|:------:|:------:|:-------:|
| `sum_of_first_n` | `(0) = 0`, `(3) = 6` | ✅ | — | ✅ |
| `factorial` | `(0) = 1`, `(4) = 24` | ✅ | — | ✅ |
| `fibonacci` | `(0) = 0`, `(1) = 1`, `(6) = 8` | ✅ | — | ✅ |
| `greatest_common_divisor` | `(12, 8) = 4`, `(7, 5) = 1` | ✅ | — | ✅ |
| `least_common_multiple` | `(4, 6) = 12`, `(6, 8) = 24` | ✅ | — | ✅ |

> **ES:** `_acc` es una variante pública sin cobertura directa en esta suite.
> **EN:** `_acc` is a public variant without direct coverage in this suite.

**ES:** La suma acumula los enteros desde `1` hasta `n`; el factorial
multiplica el mismo intervalo, con `0! = 1`. Fibonacci parte de `0, 1` y cada
término suma los dos anteriores. Euclides conserva el MCD al sustituir
`(a, b)` por `(b, a % b)` hasta que `b` es cero; el MCM usa el producto
dividido por ese MCD. Por ejemplo, `(12, 8) → (8, 4) → (4, 0)`: el MCD es
`4`. La recursión directa de Fibonacci repite subproblemas y cuesta tiempo
exponencial; los enfoques con acumulador e iterativo avanzan una vez por
término. Suma y factorial son lineales; Euclides tarda `O(log min(a,b))`
para entradas positivas. El espacio de pila de la recursión depende de la
optimización real del compilador.

**EN:** The sum accumulates integers from `1` through `n`; factorial multiplies
the same range, with `0! = 1`. Fibonacci starts at `0, 1` and each term adds
the preceding two. Euclid preserves the GCD by replacing `(a, b)` with
`(b, a % b)` until `b` is zero; LCM divides the product by that GCD. For
example, `(12, 8) → (8, 4) → (4, 0)`: the GCD is `4`. Direct recursive
Fibonacci repeats subproblems and takes exponential time; the accumulator and
iterative versions advance once per term. Sum and factorial are linear;
Euclid takes `O(log min(a,b))` for positive inputs. Recursive stack space
depends on the compiler's actual optimization.

## 🧩 Decisiones de diseño / Design decisions

**ES:** Se mantienen tres variantes para comparar las formas de expresar los
algoritmos; los helpers son `static` para no ampliar la interfaz pública.
**EN:** Three variants are retained to compare ways of expressing the
algorithms; helpers are `static` to avoid expanding the public interface.

## 🔀 Adaptaciones idiomáticas / Idiomatic adaptations

**ES:** El archivo `include/numbers.h` separa las declaraciones del código
`src/numbers.c`; los sufijos iterativos usan `_iter` en vez de `_ite`.
La suite omite `_acc` conforme al criterio de TCO de la especificación, ya que
el estándar C no lo garantiza.
**EN:** `include/numbers.h` separates declarations from `src/numbers.c`;
iterative suffixes use `_iter` instead of `_ite`. The suite omits `_acc` under
the specification's TCO criterion because the C standard does not guarantee it.

## 🚨 Indicadores de fallo / Failure indicators

**ES:** Las funciones devuelven `int` y no declaran un indicador de fallo ni
validan entradas. Son ejemplos para el dominio ensayado: no deben usarse como
validadores de negativos, desbordamiento o división entre cero.
**EN:** The functions return `int` and declare no failure indicator or input
validation. These are examples for the tested domain, not validators for
negative input, overflow, or division by zero.

## ✅ Cobertura de pruebas / Test coverage

**ES:** Los once casos de la tabla anterior se comprueban en cada uno de
`numbers_rec_test.c` y `numbers_ite_test.c`: cinco tests Criterion por archivo
agrupan sus aserciones. Los once casos de `_acc` se omiten conforme al criterio
de TCO indicado arriba; no se ejecutan indirectamente.
**EN:** Each of the eleven cases in the table above is checked in both
`numbers_rec_test.c` and `numbers_ite_test.c`: five Criterion tests per file
group their assertions. The eleven `_acc` cases are omitted under the TCO
criterion above; they are not executed indirectly.

## ⚠️ Limitaciones conocidas / Known limitations

**ES:** `int` tiene rango finito y el código no comprueba desbordamiento. Las
recursiones de suma y factorial no alcanzan su caso base con entradas negativas; el MCM de
`(0, 0)` divide entre cero. Los casos existentes no cubren estos valores.
**EN:** `int` has a finite range and the code does not check overflow. The sum
and factorial recursions do not reach their base case for negative input; LCM of `(0, 0)`
divides by zero. Existing cases do not cover those values.

---

## 📝 Notas de implementación / Implementation Notes

### 🔁 Sobre recursión con acumulador y Tail Call Optimization (TCO) / On recursion with accumulator and Tail Call Optimization (TCO)

**ES:**

Tail recursion ocurre cuando la llamada recursiva es la última acción que ejecuta una función/método; después de la llamada no hay más instrucciones, la función devuelve el resultado de la llamada recursiva. La recursión con acumulador consigue esto pasando el estado previo como parámetro a cada llamada, sin dejar trabajo pendiente en la pila.

**C no garantiza TCO.** GCC puede optimizar llamadas de cola, pero el estándar
no lo exige; el uso de pila depende de la compilación y la función.

La implementación con acumulador sirve de puente entre recursión directa e
iteración. La suite existente solo verifica las variantes recursiva e
iterativa; no demuestra el resultado de `_acc`.

**EN:**

Tail recursion occurs when the recursive call is the last action that runs a function/method; after the call there are no more instructions, the function returns the result of the recursive call. Recursion with accumulator achieves this by passing the previous state as a parameter to each call, without leaving any pending work on the stack.

**C does not guarantee TCO.** GCC may optimize tail calls, but the standard
does not require it; stack use depends on the build and the function.

The accumulator implementation bridges direct recursion and iteration. The
existing suite only verifies recursive and iterative variants; it does not
establish the result of `_acc`.

---

- **ES:** Los helpers `_help` son funciones `static` no declaradas en el header. Esta es una práctica común en C para encapsular lógica auxiliar: se mantienen en el `.c` y no forman parte de la API pública.
- **EN:** The `_help` helpers are `static` functions not declared in the header. This is a common C practice to encapsulate auxiliary logic: they stay in the `.c` and are not part of the public API.
- **ES:** C99 permite declarar `int i = 0` en la inicialización de un `for`.
- **EN:** C99 permits an `int i = 0` declaration in a `for` initializer.

---

## 🔍 Checklist de validación / Validation checklist

- [x] **ES:** Suite existente ejecutada; su salida está arriba. **EN:** Existing suite run; output is above.
- [x] **ES:** Variantes y casos omitidos declarados. **EN:** Variants and omitted cases stated.
- [x] **ES:** Límites observados y ausencia de TCO garantizado declarados. **EN:** Observed limits and lack of guaranteed TCO stated.

## 📚 Referencias / References

- [04 — Numbers](https://yorche3.github.io/programming_languages/core/foundations/04_Numbers/)
- [Criterion](https://criterion.readthedocs.io/)

---

### 🌐 Otras implementaciones / Other implementations

Este proyecto también está implementado en otros lenguajes. Explora el [repositorio principal](https://github.com/yorche3/programming_languages) para ver todas las versiones.

---

*🌐 [github.com/yorche3/programming_languages](https://github.com/yorche3/programming_languages) · [GitHub Pages](https://yorche3.github.io/programming_languages/)*
