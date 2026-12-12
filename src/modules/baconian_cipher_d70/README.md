# Baconian Five-Bit Biliteral Cipher (`baconian_cipher_d70`)

> Category: **Classical Ciphers** | Language: **C11**

## Overview

Replaces every plaintext letter by the five-bit representation of its alphabet index written in two distinct symbols, and reassembles the letter from each five-symbol group on the way back; groups whose five bits exceed the final alphabet letter are rejected as out of domain.

## Complexity Guarantees

| Metric | Asymptotic Bound |
| :--- | :--- |
| **Time Complexity** | `O(n) five-bit emission per plaintext letter` |
| **Space Complexity** | `O(1) constant per-letter bit expansion` |

## Mathematical & Safety Invariants

- Decrypting an encrypted message restores the exact plaintext letters.
- Every emitted symbol is one of the two biliteral marks and every group holds exactly five marks.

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
