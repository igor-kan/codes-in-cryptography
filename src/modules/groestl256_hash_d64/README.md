# Groestl-256 Wide-Pipe Sponge Hash (`groestl256_hash_d64`)

> Category: **Hash Functions** | Language: **C11**

## Overview

Hashes arbitrary byte strings into 256 bits with a wide-pipe construction: a 512-bit chaining state, two distinct ten-round substitution-permutation permutations P and Q, byte-wise MixBytes over GF(256), and Merkle-Damgard style length padding.

## Complexity Guarantees

| Metric | Asymptotic Bound |
| :--- | :--- |
| **Time Complexity** | `O(10) wide permutations per 64-byte block` |
| **Space Complexity** | `O(64) byte chaining state plus 64-byte buffer` |

## Mathematical & Safety Invariants

- One-shot hashing equals incremental update then finalisation.
- The 512-bit chaining state after a block remains a deterministic function of the block.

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
