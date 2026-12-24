# Salsa20 20-Round ARX Core Hash Permutation (`salsa20_core_d1224`)

> Category: **Stream Ciphers** | Language: **C11**

## Overview

Implements Bernstein's Salsa20/20 word core matching the zero-input sanity transformation and avalanche behavior.

## Complexity Guarantees

| Metric | Asymptotic Bound |
| :--- | :--- |
| **Time Complexity** | `O(1) 10 double-round column/row ARX permutation` |
| **Space Complexity** | `O(1)` |

## Mathematical & Safety Invariants

- Input word perturbations diffuse across output words deterministically.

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
