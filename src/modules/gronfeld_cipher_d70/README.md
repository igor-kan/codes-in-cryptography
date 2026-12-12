# Gronsfeld Numeric-Key Polyalphabetic Cipher (`gronfeld_cipher_d70`)

> Category: **Classical Ciphers** | Language: **C11**

## Overview

Shifts each plaintext letter through the alphabet by the decimal digit of a repeating numeric key and reverses the shift on decryption, accepting only the digits zero through nine in the key and letters in the message.

## Complexity Guarantees

| Metric | Asymptotic Bound |
| :--- | :--- |
| **Time Complexity** | `O(n) modular letter shifts driven by repeating decimal key digits` |
| **Space Complexity** | `O(1) shift table plus its active length` |

## Mathematical & Safety Invariants

- Decrypting an encrypted message restores the exact plaintext letters.
- Every stored key shift lies in the range zero through nine inclusive.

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
