# Bazeries Polybius Block-Reversal Cipher (`bazeries_cipher_d73`)

> Category: **Classical Ciphers** | Language: **C11**

## Overview

Maps each plaintext letter to row-column coordinates in a keyed 5x5 Polybius square, reverses consecutive coordinate-digit blocks whose sizes cycle through a numeric key, and decrypts by reversing the same blocks before resolving coordinates back to letters.

## Complexity Guarantees

| Metric | Asymptotic Bound |
| :--- | :--- |
| **Time Complexity** | `O(n) Polybius coordinate expansion plus cyclic block reversal over n letters` |
| **Space Complexity** | `O(d) block digit pattern plus O(n) coordinate digit scratch` |

## Mathematical & Safety Invariants

- Decrypting an encrypted message restores the original uppercase letters with J folded to I.
- Every ciphertext character is a decimal coordinate digit and blocks follow the cyclic numeric pattern.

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
