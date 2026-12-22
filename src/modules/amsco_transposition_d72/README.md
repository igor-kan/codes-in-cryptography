# AMSCO Alternating-Cell Transposition Cipher (`amsco_transposition_d72`)

> Category: **Classical Ciphers** | Language: **C11**

## Overview

Fills an alternating 1-letter and 2-letter cell grid row by row beneath a keyword, reads complete columns top to bottom in keyword order, and reconstructs the exact cell lengths from the message length to decrypt in reverse.

## Complexity Guarantees

| Metric | Asymptotic Bound |
| :--- | :--- |
| **Time Complexity** | `O(n) fill and column read over n message letters with 1-2 alternating cells` |
| **Space Complexity** | `O(k) sorted column order plus O(n) bounded grid scratch` |

## Mathematical & Safety Invariants

- Decrypting an encrypted message restores the exact uppercase plaintext letters.
- Cells alternate between one and two letters in global cell-index order across every row.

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
