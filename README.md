# C

Proyectos en **C99**, compilados con **GCC** y probados con **Criterion**.

Usa `make` como build system y [Criterion](https://github.com/Snaipe/Criterion) como framework de pruebas unitarias.

---

## 📂 Módulos / Modules

| Módulo | Descripción |
|--------|-------------|
| [`core/foundations/`](core/foundations/) | **Fase 0 — Fundamentos**: `hello_world`, `hello_user`, `calculator`, `numbers` |
| [`core/algorithms/`](core/algorithms/) | **Fase 1 — Algoritmos Puros**: `naive_sort`, `data_structures_basics`, `data_structures_advanced`, `efficient_sort`, `distributed_sort` |

---

### ▶️ Comenzar / Getting Started

```bash
# Hello, World!
cd core/foundations/helloworld && make run

# Hello, User!
cd core/foundations/hellouser && make run

# Calculator Tests
cd core/foundations/unit_test/calculator && make test

# Numbers Tests
cd core/foundations/numbers && make test

# Naive Sort Tests
cd core/algorithms/naive_sort && make test

# Data Structures Basics Tests
cd core/algorithms/data_structures_basics && make test

# Data Structures Advanced Tests
cd core/algorithms/data_structures_advanced && make test

# Efficient Sort Tests
cd core/algorithms/efficient_sort && make test

# Distributed Sort Tests
cd core/algorithms/distributed_sort && make test
```

---

### 📦 Requisitos / Requirements

| Herramienta | Instalación |
|-------------|-------------|
| [GCC](https://gcc.gnu.org/) | `sudo apt install gcc` (Linux) / `winget install GCC.GCC` (Windows) |
| [Make](https://www.gnu.org/software/make/) | `sudo apt install make` (Linux) |
| [Criterion](https://github.com/Snaipe/Criterion) | `sudo apt install libcriterion-dev` (Linux) |

```bash
# Verificar instalación
gcc --version && make --version && pkg-config --modversion criterion
```

---

### 🌐 Otras implementaciones / Other implementations

Este proyecto también está implementado en otros lenguajes. Explora el [repositorio principal](https://github.com/yorche3/programming_languages) para ver todas las versiones.

---

*🌐 [github.com/yorche3/programming_languages](https://github.com/yorche3/programming_languages) · [GitHub Pages](https://yorche3.github.io/programming_languages/)*