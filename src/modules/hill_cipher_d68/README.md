# Hill 2x2 Matrix Block Cipher modulo 26 (`hill_cipher_d68`)

> Category: **Classical Ciphers** | Language: **C11**

## Overview

Encrypts pairs of letters as vectors multiplied by an invertible 2x2 matrix modulo 26 and decrypts with the modular matrix inverse, rejecting any key whose determinant is not a unit in the ring of integers modulo 26.

## Complexity Guarantees

| Metric | Asymptotic Bound |
| :--- | :--- |
| **Time Complexity** | `O(n) matrix-vector products over two-symbol blocks` |
| **Space Complexity** | `O(1) four-entry matrix plus its four-entry inverse` |

## Mathematical & Safety Invariants

- Decrypting an encrypted message restores every plaintext letter pair.
- A key is accepted only when its determinant has a multiplicative inverse modulo 26.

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
