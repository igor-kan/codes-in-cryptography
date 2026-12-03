# Winternitz One-Time Signature with Base-16 Hash Chains (`winternitz_ots_d65`)

> Category: **Digital Signatures** | Language: **C11**

## Overview

Implements a Winternitz one-time signature over SHA-256 with digit width four: eighteen hash chains cover sixteen message-digest nibbles plus a two-nibble checksum, the public key stores the fifteenth hash iterate of each secret, and verification advances each signature element by the complement digit.

## Complexity Guarantees

| Metric | Asymptotic Bound |
| :--- | :--- |
| **Time Complexity** | `O(16 * 15) hash evaluations for key generation and signing` |
| **Space Complexity** | `O(18) 32-byte secret and public chain values` |

## Mathematical & Safety Invariants

- A signature produced from a private key verifies against the matching public key.
- Flipping any signature byte or changing the message makes verification fail.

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
