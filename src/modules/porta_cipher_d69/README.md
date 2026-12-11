# Porta Reciprocal Polyalphabetic Cipher (`porta_cipher_d69`)

> Category: **Classical Ciphers** | Language: **C11**

## Overview

Maps each key letter to one of thirteen reciprocal substitution groups and transforms plaintext letters by matching the lower half A-to-M against the upper half N-to-Z; applying the same transform twice recovers the input, so one routine serves for encryption and decryption.

## Complexity Guarantees

| Metric | Asymptotic Bound |
| :--- | :--- |
| **Time Complexity** | `O(n) lookup-free letter transforms across 13 key groups` |
| **Space Complexity** | `O(k) per-letter key groups for k keyword letters` |

## Mathematical & Safety Invariants

- Applying the cipher transform twice restores the original letter.
- The key group index is always half of an alphabet position in 0..25.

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
