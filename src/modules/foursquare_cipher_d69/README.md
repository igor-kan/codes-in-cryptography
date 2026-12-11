# Four-Square Digraph Substitution Cipher (`foursquare_cipher_d69`)

> Category: **Classical Ciphers** | Language: **C11**

## Overview

Encrypts letter pairs by combining row and column coordinates taken from a plain 5x5 square and two keyword-mixed squares, merging the letters I and J; decryption reverses the coordinate exchange so every accepted digraph is restored exactly.

## Complexity Guarantees

| Metric | Asymptotic Bound |
| :--- | :--- |
| **Time Complexity** | `O(n) digraph lookups over fixed 5x5 squares` |
| **Space Complexity** | `O(1) three 25-letter squares` |

## Mathematical & Safety Invariants

- Decrypting an encrypted even-length message restores the exact plaintext letters.
- Both keyed squares always contain all 25 letters of the merged I/J alphabet.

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
