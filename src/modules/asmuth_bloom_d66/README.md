# Asmuth-Bloom CRT Threshold Secret Sharing (`asmuth_bloom_d66`)

> Category: **Secret Sharing** | Language: **C11**

## Overview

Splits a secret below a small prime modulus into five shares over pairwise-coprime primes with a threshold of three: the secret is offset by a random multiple of the secret modulus and reduced modulo each public modulus, and any three shares are recombined with the Chinese remainder theorem before reducing modulo the secret prime.

## Complexity Guarantees

| Metric | Asymptotic Bound |
| :--- | :--- |
| **Time Complexity** | `O(t) modular inversions for a t-of-n reconstruction` |
| **Space Complexity** | `O(n) share residues plus a fixed modulus table` |

## Mathematical & Safety Invariants

- Any three distinct shares reconstruct the original secret exactly.
- The random offset keeps the shared value below the product of any authorized triple.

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
