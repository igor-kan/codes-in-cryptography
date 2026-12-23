# Shamir (t, n) Threshold Secret Sharing Over GF(257) (`shamir_gf257_d1223`)

> Category: **Threshold Cryptography** | Language: **C11**

## Overview

Evaluates degree-(t-1) polynomials over prime field GF(257) to split secrets and reconstruct identically from any t distinct shares.

## Complexity Guarantees

| Metric | Asymptotic Bound |
| :--- | :--- |
| **Time Complexity** | `O(t^2) Lagrange basis reconstruction at x = 0` |
| **Space Complexity** | `O(t)` |

## Mathematical & Safety Invariants

- Any subset of t distinct shares reconstructs exact secret while f(0) stays uniform.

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
