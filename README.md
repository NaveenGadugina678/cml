# cml

Lightweight, zero-dependency C libraries for matrix operations and terminal plotting, built using only the C standard library.

## Features

- **Matrix Library (`src/mat`)**: Row-major `float` matrix primitives with element-wise operations, generator hooks, Mean Squared Error (MSE) loss, and cache-friendly `i-k-j` matrix multiplication.
- **Terminal Plotting (`src/plt`)**: UTF-8 histogram rendering directly in the terminal using Unicode block characters (`▁`–`█`).
- **Examples & Benchmarks**: Includes an XOR neural network training demo (`src/main.c`) and a `512 × 512` matrix multiplication benchmark (`src/bechmark.c`).
- **Zero External Dependencies**: Uses only standard C headers (`<stdint.h>`, `<stddef.h>`, `<stdio.h>`, `<stdlib.h>`, `<string.h>`, `<assert.h>`, `<stdbool.h>`, `<time.h>`).

## Project Structure

```text
cml/
├── src/
│   ├── mat/
│   │   ├── mat.c          # Matrix operations implementation
│   │   └── mat.h          # Mat struct and matrix API declarations
│   ├── plt/
│   │   ├── plt.c          # Terminal histogram implementation
│   │   └── plt.h          # Plotting API declarations
│   ├── bechmark.c         # 512x512 mat_mul performance benchmark
│   └── main.c             # XOR neural network example
├── test/
│   ├── helpers.h          # Test utilities (mat_eq)
│   ├── run_tests.sh       # Bash test runner for compiled test binaries
│   ├── test_dummy.c       # Smoke test
│   ├── test_mat_gen.c     # Unit tests for mat_gen
│   └── test_mat_mul.c     # Unit tests for mat_mul
├── .gitignore
└── README.md

