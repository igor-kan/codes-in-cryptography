# Deterministic Miller-Rabin Primality Test (`miller_rabin_d68`)

> Category: **Number Theory** | Language: **C11**

## Overview

Tests an odd integer for primality by writing n-1 as d multiplied by a power of two and checking whether every fixed witness base is a strong probable prime residue, combining a small-prime sieve shortcut with the strong witness loop to give deterministic results for machine-word inputs.

## Complexity Guarantees

| Metric | Asymptotic Bound |
| :--- | :--- |
| **Time Complexity** | `O(k log^3 n) modular multiplications for k fixed witness bases` |
| **Space Complexity** | `O(1) twelve witness bases plus logarithmic scratch words` |

## Mathematical & Safety Invariants

- Prime inputs are reported prime and composite inputs are reported composite.
- The next prime search returns an odd prime strictly at or above the start value.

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
