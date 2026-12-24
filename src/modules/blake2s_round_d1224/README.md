# RFC 7693 BLAKE2s-256 Single-Block Hash & G-Mixing Compression (`blake2s_round_d1224`)

> Category: **Cryptographic Hash Functions** | Language: **C11**

## Overview

Implements RFC 7693 BLAKE2s-256 initialization, SIGMA message permutation, G mixing, and finalization matching the reference vector for 'abc'.

## Complexity Guarantees

| Metric | Asymptotic Bound |
| :--- | :--- |
| **Time Complexity** | `O(1) 10-round ARX BLAKE2s compression` |
| **Space Complexity** | `O(1)` |

## Mathematical & Safety Invariants

- Matches exact RFC 7693 BLAKE2s-256 digest for ASCII 'abc' (508c5e8c...86675982).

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
