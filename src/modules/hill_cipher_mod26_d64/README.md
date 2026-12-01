# Hill Cipher with Modular Matrix Inverse over Z26 (`hill_cipher_mod26_d64`)

> Category: **Classical Ciphers** | Language: **C11**

## Overview

Encrypts uppercase text three letters at a time by multiplying a column vector modulo 26 with a 3x3 key matrix, and decrypts with the modular adjugate inverse computed at key setup when the determinant is coprime to 26.

## Complexity Guarantees

| Metric | Asymptotic Bound |
| :--- | :--- |
| **Time Complexity** | `O(27) per three-letter block for a fixed 3x3 key` |
| **Space Complexity** | `O(1) 3x3 key and inverse matrices` |

## Mathematical & Safety Invariants

- Applying the inverse matrix recovers every plaintext block exactly.
- Key setup rejects any matrix whose determinant is not coprime to 26.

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
