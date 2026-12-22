# Spiral Route Transposition Cipher (`route_spiral_cipher_d72`)

> Category: **Classical Ciphers** | Language: **C11**

## Overview

Writes plaintext row-major into a rectangular grid sized by a fixed column count, reads occupied cells in clockwise inward-spiraling route order, and replays the identical spiral to place ciphertext cells back into their row-major slots during decryption.

## Complexity Guarantees

| Metric | Asymptotic Bound |
| :--- | :--- |
| **Time Complexity** | `O(rows * cols) spiral traversal plus linear grid fill and reconstruction` |
| **Space Complexity** | `O(n) bounded grid positions and normalized text buffer` |

## Mathematical & Safety Invariants

- Decrypting an encrypted message restores the exact uppercase plaintext letters.
- The spiral traversal visits every occupied grid slot exactly once and skips padding slots.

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
