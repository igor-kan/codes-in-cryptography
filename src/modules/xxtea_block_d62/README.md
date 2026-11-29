# XXTEA Corrected Block TEA Variable-Length Cipher (`xxtea_block_d62`)

> Category: **Block Ciphers** | Language: **C11**

## Overview

Encrypts and decrypts variable-length 32-bit word arrays with the Corrected Block TEA mix that folds every word into the running sum and four-word key.

## Complexity Guarantees

| Metric | Asymptotic Bound |
| :--- | :--- |
| **Time Complexity** | `O(6 + 52/n) rounds over n 32-bit words` |
| **Space Complexity** | `O(1) in-place` |

## Mathematical & Safety Invariants

- Decryption inverts encryption exactly for every block length of two or more words.
- Encryption is deterministic and depends on the entire key schedule.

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
