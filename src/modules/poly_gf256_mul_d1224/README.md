# Constant-Time AES GF(2^8) Polynomial Multiplication & Inverse (`poly_gf256_mul_d1224`)

> Category: **Finite Field Arithmetic** | Language: **C11**

## Overview

Computes constant-time AES Rijndael field multiplication and Fermat multiplicative inverse x^254 mod (x^8 + x^4 + x^3 + x + 1).

## Complexity Guarantees

| Metric | Asymptotic Bound |
| :--- | :--- |
| **Time Complexity** | `O(1) branchless 8-step carry-less multiply mod 0x11B` |
| **Space Complexity** | `O(1)` |

## Mathematical & Safety Invariants

- Every non-zero element satisfies mul(x, inv(x)) == 1 across all 255 non-zero bytes.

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
