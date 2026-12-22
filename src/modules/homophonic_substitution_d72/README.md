# Keyed Homophonic Substitution Cipher (`homophonic_substitution_d72`)

> Category: **Classical Ciphers** | Language: **C11**

## Overview

Assigns three distinct two-digit homophones to each letter of a keyed alphabet through a coprime affine stride over one hundred slots, cycles homophones per letter occurrence during encryption, and resolves every pair through the inverse lookup table during decryption.

## Complexity Guarantees

| Metric | Asymptotic Bound |
| :--- | :--- |
| **Time Complexity** | `O(n) variable code emission over n message letters into two-digit homophones` |
| **Space Complexity** | `O(1) 26-letter keyed alphabet, 78 homophone codes, and 100-slot inverse table` |

## Mathematical & Safety Invariants

- Decoding an encoded message restores the exact uppercase plaintext letters.
- Every encoded character is a decimal digit and each emitted pair maps to exactly one letter.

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
