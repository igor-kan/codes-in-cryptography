# CMAC-AES-128 Block-Cipher Message Authentication (`cmac_aes128_d62`)

> Category: **Message Authentication** | Language: **C11**

## Overview

Derives CMAC subkeys from the AES-128 encryption of the zero block and authenticates variable-length messages with cipher block chaining and conditional final masks.

## Complexity Guarantees

| Metric | Asymptotic Bound |
| :--- | :--- |
| **Time Complexity** | `O(n/16) AES-128 block encryptions` |
| **Space Complexity** | `O(1) 176-byte round-key schedule` |

## Mathematical & Safety Invariants

- The tag is deterministic for a fixed key and message.
- Any changed message byte changes the 128-bit authentication tag.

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
