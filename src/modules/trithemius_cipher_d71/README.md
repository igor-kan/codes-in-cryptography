# Trithemius Progressive-Shift Cipher (`trithemius_cipher_d71`)

> Category: **Classical Ciphers** | Language: **C11**

## Overview

Advances the shift amount by one after every letter so successive plaintext symbols are translated through consecutive rows of the tabula recta, with an optional starting offset and an inverse walk that subtracts the same growing shift during decryption.

## Complexity Guarantees

| Metric | Asymptotic Bound |
| :--- | :--- |
| **Time Complexity** | `O(n) single pass advancing the shift by one per letter position modulo twenty-six` |
| **Space Complexity** | `O(1) constant starting-shift configuration state` |

## Mathematical & Safety Invariants

- Decrypting an encrypted message restores the exact plaintext letters.
- The initial shift configuration is always confined to the twenty-six alphabet residues.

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
