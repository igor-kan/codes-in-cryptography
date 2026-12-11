# Affine Modular Substitution Cipher (`affine_cipher_d69`)

> Category: **Classical Ciphers** | Language: **C11**

## Overview

Encrypts uppercase letters through the affine map x -> (a*x + b) mod 26 and decrypts with the modular inverse of the multiplier; a key is accepted only when the multiplier is a unit in the integers modulo 26.

## Complexity Guarantees

| Metric | Asymptotic Bound |
| :--- | :--- |
| **Time Complexity** | `O(n) modular letter transforms over the 26-letter alphabet` |
| **Space Complexity** | `O(1) two key coefficients plus their modular inverse` |

## Mathematical & Safety Invariants

- Decrypting an encrypted message restores the exact plaintext letters.
- Every accepted multiplier owns a unique inverse modulo 26.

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
