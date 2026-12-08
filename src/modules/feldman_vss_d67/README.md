# Feldman Verifiable Secret Sharing over a Prime-Order Group (`feldman_vss_d67`)

> Category: **Secret Sharing** | Language: **C11**

## Overview

Shares a secret as the constant term of a random polynomial over a prime field, publishes generator commitments to every coefficient, lets each holder check its share against the commitments, and reconstructs the secret from any threshold-sized subset using Lagrange interpolation in the field of the group order.

## Complexity Guarantees

| Metric | Asymptotic Bound |
| :--- | :--- |
| **Time Complexity** | `O(t n) group exponentiations to split and O(t^2) scalar operations to reconstruct` |
| **Space Complexity** | `O(n) scalar shares plus O(t) group commitments` |

## Mathematical & Safety Invariants

- Every honestly generated share satisfies its commitment verification equation.
- Any threshold-sized subset of distinct shares reconstructs the original secret.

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
