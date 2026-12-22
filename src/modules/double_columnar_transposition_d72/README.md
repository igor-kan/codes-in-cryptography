# Double Columnar Transposition Cipher (`double_columnar_transposition_d72`)

> Category: **Classical Ciphers** | Language: **C11**

## Overview

Applies two successive columnar transpositions with independent keywords, reading each pass column by column in stable sorted keyword order, and decrypts by reversing the column permutations from the second keyword back through the first.

## Complexity Guarantees

| Metric | Asymptotic Bound |
| :--- | :--- |
| **Time Complexity** | `O(n) two sequential columnar reorderings over n message letters` |
| **Space Complexity** | `O(k1 + k2) sorted column permutations plus O(n) intermediate scratch` |

## Mathematical & Safety Invariants

- Decrypting an encrypted message restores the exact uppercase plaintext letters.
- Equal keyword letters preserve their left-to-right column index order in every pass.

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
