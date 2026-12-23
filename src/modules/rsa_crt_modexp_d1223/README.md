# Garner CRT-Accelerated Modular Exponentiation Recombinator (`rsa_crt_modexp_d1223`)

> Category: **Public-Key Arithmetic** | Language: **C11**

## Overview

Computes m^d mod (p * q) via reduced exponents mod p-1 and q-1 and Garner's Chinese Remainder recombination formula.

## Complexity Guarantees

| Metric | Asymptotic Bound |
| :--- | :--- |
| **Time Complexity** | `O(log p + log q) CRT exponentiation + Garner step` |
| **Space Complexity** | `O(1)` |

## Mathematical & Safety Invariants

- CRT result equals direct m^d mod (p * q) across test plaintexts.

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
