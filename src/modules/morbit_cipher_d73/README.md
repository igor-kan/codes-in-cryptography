# Morbit Morse Pair-Digit Fractionation Cipher (`morbit_cipher_d73`)

> Category: **Classical Ciphers** | Language: **C11**

## Overview

Expands each plaintext letter into dot-dash Morse with separating x marks, groups the symbol stream into pairs, substitutes every pair with a keyed decimal digit through a shuffled nine-slot mapping, and decodes pairs back into Morse during decryption.

## Complexity Guarantees

| Metric | Asymptotic Bound |
| :--- | :--- |
| **Time Complexity** | `O(n) Morse expansion and pairwise digit substitution over n message letters` |
| **Space Complexity** | `O(1) 26-entry Morse table plus 9 pair-digit mapping slots` |

## Mathematical & Safety Invariants

- Decrypting an encrypted message restores the exact uppercase plaintext letters.
- Each ciphertext character is a decimal digit from 1 through 9 and odd symbol streams carry one trailing separator pad.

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
