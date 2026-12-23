# Chaocipher Dynamic Two-Alphabet Permuting Cipher (`chaocipher_d73`)

> Category: **Classical Ciphers** | Language: **C11**

## Overview

Maintains independent keyed left and right alphabets, emits the left-alphabet letter aligned with each plaintext position in the right alphabet, then rotates and shuffles both alphabets so decryption replays the identical permutation sequence.

## Complexity Guarantees

| Metric | Asymptotic Bound |
| :--- | :--- |
| **Time Complexity** | `O(n) dynamic two-alphabet lookup over n message letters with per-symbol alphabet permutations` |
| **Space Complexity** | `O(1) two 26-letter alphabets permuted in place per message symbol` |

## Mathematical & Safety Invariants

- Decrypting an encrypted message restores the exact uppercase plaintext letters.
- Both alphabets remain permutations of A through Z after every per-letter rotate-and-insert update.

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
