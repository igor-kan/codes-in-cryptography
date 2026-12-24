# Short Weierstrass Elliptic Curve Scalar Multiply Over GF(p) (`ec_fp_add_d1224`)

> Category: **Elliptic Curve Cryptography** | Language: **C11**

## Overview

Implements elliptic curve group addition, doubling, and scalar multiplication on y^2 = x^3 + a*x + b (mod p) over a test prime.

## Complexity Guarantees

| Metric | Asymptotic Bound |
| :--- | :--- |
| **Time Complexity** | `O(log k) double-and-add projective/affine point scalar multiply` |
| **Space Complexity** | `O(1)` |

## Mathematical & Safety Invariants

- Satisfies scalar distributivity (k1 + k2)*G == k1*G + k2*G.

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
