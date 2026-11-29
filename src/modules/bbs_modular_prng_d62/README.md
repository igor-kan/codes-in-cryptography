# Blum Blum Shub Quadratic-Residue Bit Generator (`bbs_modular_prng_d62`)

> Category: **Pseudorandom Generators** | Language: **C11**

## Overview

Generates provably hard bits by iterated squaring modulo a Blum integer whose prime factors are both congruent to three modulo four.

## Complexity Guarantees

| Metric | Asymptotic Bound |
| :--- | :--- |
| **Time Complexity** | `O(1) 128-bit modular squaring per bit` |
| **Space Complexity** | `O(1) state` |

## Mathematical & Safety Invariants

- Every emitted bit is the parity of a quadratic residue modulo the Blum integer.
- The state after each step is exactly the previous state squared modulo the modulus.

## Module Architecture

| File | Lifecycle Role |
| :--- | :--- |
| `types.h` | Stage 01 |
| `errors.h` | Stage 02 |
| `interface.h` | Stage 03 |
| `core.c` | Stage 04 |
| `validation.c` | Stage 05 |
| `fast_path.c` | Stage 06 |
| `concurrent.c` | Stage 07 |
| `invariants.c` | Stage 08 |
| `unit_tests.c` | Stage 09 |
| `property_tests.c` | Stage 10 |
| `benchmark.c` | Stage 11 |
| `README.md` | Stage 12 |

## Verification & Execution Example

```text
gcc -std=c11 -O2 -Wall -Wextra -Werror -pthread core.c validation.c fast_path.c concurrent.c invariants.c unit_tests.c -lm -o test_bin && ./test_bin
```

---
© 2026 Igor Kan
