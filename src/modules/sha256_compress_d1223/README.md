# FIPS 180-4 SHA-256 Full Single/Multi-Block Hash Function (`sha256_compress_d1223`)

> Category: **Cryptographic Hash Functions** | Language: **C11**

## Overview

Implements FIPS 180-4 SHA-256 message schedule, Ch/Maj/Sigma functions, padding, and big-endian digest output.

## Complexity Guarantees

| Metric | Asymptotic Bound |
| :--- | :--- |
| **Time Complexity** | `O(B) 64-round Merkle-Damgard compression` |
| **Space Complexity** | `O(1)` |

## Mathematical & Safety Invariants

- Matches exact FIPS 180-4 digest for ASCII 'abc' (ba7816bf...f20015ad).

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
