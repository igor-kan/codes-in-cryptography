# Two-Square Digraph Cipher (`two_square_cipher_d72`)

> Category: **Classical Ciphers** | Language: **C11**

## Overview

Builds two 5x5 Polybius squares from separate keywords and maps each plaintext digraph by taking the row of the first square's first letter with the column of the second square's second letter, then the complementary corners to decrypt.

## Complexity Guarantees

| Metric | Asymptotic Bound |
| :--- | :--- |
| **Time Complexity** | `O(n) digraph encryption over n letters with constant-time 5x5 table lookups` |
| **Space Complexity** | `O(1) two 25-letter squares and inverse position tables` |

## Mathematical & Safety Invariants

- Decrypting an encrypted even-length message restores the exact uppercase plaintext letters.
- The Latin letter J is folded into I inside the 25-letter classical square.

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
