# Finite-Field Diffie-Hellman Key Agreement (`dh_key_exchange_d68`)

> Category: **Key Exchange** | Language: **C11**

## Overview

Implements textbook Diffie-Hellman over a prime field: each party raises the agreed generator to a private exponent to publish a public value, then raises the peer public value to its own private exponent, and both parties provably arrive at the same shared field element.

## Complexity Guarantees

| Metric | Asymptotic Bound |
| :--- | :--- |
| **Time Complexity** | `O(log p) modular multiplications per public value and shared secret` |
| **Space Complexity** | `O(1) two public parameters plus two private and public words` |

## Mathematical & Safety Invariants

- Both parties compute an identical shared secret from their private exponents.
- Each published value and shared secret lies strictly inside the prime field.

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
