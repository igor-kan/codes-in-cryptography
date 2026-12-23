# RFC 2104 HMAC-SHA-256 Keyed Message Authentication Code (`hmac_sha256_d1223`)

> Category: **Message Authentication** | Language: **C11**

## Overview

Computes authentic HMAC-SHA-256 with ipad (0x36) and opad (0x5c) key derivation and matches RFC 4231 Test Case 2.

## Complexity Guarantees

| Metric | Asymptotic Bound |
| :--- | :--- |
| **Time Complexity** | `O(N) inner + outer SHA-256 keyed pad hashing` |
| **Space Complexity** | `O(1)` |

## Mathematical & Safety Invariants

- Matches RFC 4231 Test Case 2 (key='Jefe', msg='what do ya want for nothing?').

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
