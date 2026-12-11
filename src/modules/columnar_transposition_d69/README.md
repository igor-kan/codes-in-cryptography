# Columnar Transposition Keyword Cipher (`columnar_transposition_d69`)

> Category: **Classical Ciphers** | Language: **C11**

## Overview

Writes the message row-wise into columns labeled by the alphabetical ranks of a keyword and reads the columns in rank order to form the ciphertext; decryption rebuilds each column length and scatters symbols back into the original row-major grid, including the partially filled final row.

## Complexity Guarantees

| Metric | Asymptotic Bound |
| :--- | :--- |
| **Time Complexity** | `O(n c) column scans for c keyword columns and n symbols` |
| **Space Complexity** | `O(c) column ordering plus a 16-entry offset table` |

## Mathematical & Safety Invariants

- Decrypting an encrypted message restores the exact plaintext sequence.
- The keyword rank order is always a permutation of the column indices.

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
