# Playfair 5x5 Digraph Substitution Cipher (`playfair_digraph_d63`)

> Category: **Classical Ciphers** | Language: **C11**

## Overview

Encrypts normalized letter digraphs on a keyword-derived 5x5 square using row shift, column shift, and rectangle substitution while inserting filler letters for repeated pairs.

## Complexity Guarantees

| Metric | Asymptotic Bound |
| :--- | :--- |
| **Time Complexity** | `O(n) digraph scan with constant-time table lookups` |
| **Space Complexity** | `O(1) 25-cell key square` |

## Mathematical & Safety Invariants

- Decryption reverses every digraph rule and restores the padded plaintext exactly.
- Every ciphertext letter belongs to the same key square as the plaintext.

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
