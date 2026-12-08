# ADFGVX Fractionating Transposition Cipher (`adfgvx_cipher_d67`)

> Category: **Classical Ciphers** | Language: **C11**

## Overview

Encrypts alphanumeric text with the ADFGVX field cipher: a keyed 6x6 Polybius square converts each symbol into a two-letter coordinate pair drawn from A, D, F, G, V, X, and a ragged columnar transposition keyed by a keyword permutes the fractionated stream before it is read out column by column.

## Complexity Guarantees

| Metric | Asymptotic Bound |
| :--- | :--- |
| **Time Complexity** | `O(n k) ragged columnar transposition over a period-k keyword` |
| **Space Complexity** | `O(36) Polybius square plus a period-sized permutation vector` |

## Mathematical & Safety Invariants

- Decryption inverts the columnar transposition and the Polybius lookup to restore the plaintext exactly.
- The fractionated stream uses only the six coordinate letters and doubles the symbol count.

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
