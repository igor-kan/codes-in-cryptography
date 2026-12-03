# SM3 256-Bit Cryptographic Hash with Merkle-Damgard Padding (`sm3_hash_d65`)

> Category: **Hash Functions** | Language: **C11**

## Overview

Hashes arbitrary byte strings into 256 bits with the SM3 iterative compression function: message-word expansion W and W-prime schedules, boolean FF and GG selectors, permutation functions P0 and P1, and big-endian Merkle-Damgard length padding.

## Complexity Guarantees

| Metric | Asymptotic Bound |
| :--- | :--- |
| **Time Complexity** | `O(64) compression rounds per 512-bit block` |
| **Space Complexity** | `O(8) chaining words plus one 64-byte buffer` |

## Mathematical & Safety Invariants

- One-shot hashing equals incremental update followed by finalisation.
- The SM3 test vector for abc equals the published 256-bit digest.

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
