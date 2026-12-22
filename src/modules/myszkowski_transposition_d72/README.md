# Myszkowski Transposition Cipher (`myszkowski_transposition_d72`)

> Category: **Classical Ciphers** | Language: **C11**

## Overview

Writes the plaintext into rows beneath a keyword and reads columns by rank while treating repeated keyword letters as one tied rank, emitting every tied column row-by-row before advancing to the next rank and inverting the same order to decrypt.

## Complexity Guarantees

| Metric | Asymptotic Bound |
| :--- | :--- |
| **Time Complexity** | `O(n) single grid pass over n message letters with key rank grouping` |
| **Space Complexity** | `O(k) key ranks for k key letters plus O(1) working state` |

## Mathematical & Safety Invariants

- Decrypting an encrypted message restores the exact uppercase plaintext letters.
- Tied keyword letters share one rank and are emitted in left-to-right column order per row.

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
