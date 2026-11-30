# ISAAC 256-Word Cryptographic Pseudorandom Engine (`isaac_csprng_d63`)

> Category: **Pseudorandom Generators** | Language: **C11**

## Overview

Implements the ISAAC cryptographically strong pseudorandom generator with the four-way shift/xor mixing phase, 128-word feedback offset, and a 256-word result buffer refreshed in one pass.

## Complexity Guarantees

| Metric | Asymptotic Bound |
| :--- | :--- |
| **Time Complexity** | `O(256) amortized per generated 32-bit word` |
| **Space Complexity** | `O(2 KB) 256-word state and result array` |

## Mathematical & Safety Invariants

- The same seed reproduces the same keystream on independent states.
- Every generated word is a deterministic function of the seeded 256-word state.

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
