# Nihilist Polybius Coordinate Sum Cipher (`nihilist_cipher_d72`)

> Category: **Classical Ciphers** | Language: **C11**

## Overview

Maps each plaintext letter to its two-digit row-column coordinate in a classical 5x5 Polybius square, adds the matching repeating-key letter coordinate numerically, and emits each sum as a zero-padded three-digit group that subtracts back to the original coordinate during decryption.

## Complexity Guarantees

| Metric | Asymptotic Bound |
| :--- | :--- |
| **Time Complexity** | `O(n) coordinate addition over n message letters against a repeating key` |
| **Space Complexity** | `O(k) key coordinates for k key letters plus constant-size Polybius mapping` |

## Mathematical & Safety Invariants

- Decrypting an encrypted message restores the exact uppercase plaintext letters.
- The Latin letter J is folded into I before coordinate lookup and every output group is three decimal digits.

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
