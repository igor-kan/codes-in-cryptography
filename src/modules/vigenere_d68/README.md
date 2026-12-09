# Vigenère Polyalphabetic Substitution Cipher (`vigenere_d68`)

> Category: **Classical Ciphers** | Language: **C11**

## Overview

Encrypts uppercase text by shifting each letter through a repeating keyword of A-to-Z offsets, cycling the keyword one position per plaintext symbol and reducing every sum modulo the twenty-six-letter alphabet; decryption applies the negated shifts so the process is an exact inverse.

## Complexity Guarantees

| Metric | Asymptotic Bound |
| :--- | :--- |
| **Time Complexity** | `O(n) modular letter shifts over an uppercase alphabet` |
| **Space Complexity** | `O(k) keyword shifts for a keyword of length k` |

## Mathematical & Safety Invariants

- Decrypting an encrypted message restores the exact plaintext letters.
- Every output symbol stays in the uppercase A-to-Z range for valid inputs.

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
