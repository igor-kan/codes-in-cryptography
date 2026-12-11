# Lucas-Lehmer Mersenne Primality Test (`lucas_lehmer_mersenne_d69`)

> Category: **Number Theory** | Language: **C11**

## Overview

Tests whether the Mersenne number 2^p - 1 is prime for a prime exponent p by iterating the Lucas-Lehmer recurrence s -> s^2 - 2 modulo 2^p - 1 for p-2 steps and reporting primality exactly when the final residue is zero.

## Complexity Guarantees

| Metric | Asymptotic Bound |
| :--- | :--- |
| **Time Complexity** | `O(p log p) modular squarings for exponent p` |
| **Space Complexity** | `O(1) two machine words plus 128-bit products` |

## Mathematical & Safety Invariants

- The test reports prime exactly for the known Mersenne-prime exponents within the supported range.
- Every intermediate residue remains a canonical value below the Mersenne modulus.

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
