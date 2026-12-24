# FIPS 180-4 SHA-512 64-Bit Message Schedule & Compression Step (`sha512_sched_d1224`)

> Category: **Cryptographic Hash Functions** | Language: **C11**

## Overview

Executes the 64-bit FIPS 180-4 SHA-512 schedule expansion (sigma0/sigma1) and full 80-round compression function over 1024-bit blocks.

## Complexity Guarantees

| Metric | Asymptotic Bound |
| :--- | :--- |
| **Time Complexity** | `O(1) 80-word 64-bit sigma message schedule` |
| **Space Complexity** | `O(1)` |

## Mathematical & Safety Invariants

- Compression is deterministic and diffuses single-bit flips across all 8 64-bit state words.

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
