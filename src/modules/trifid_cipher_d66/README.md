# Keyed Trifid Fractionating Polygraphic Cipher (`trifid_cipher_d66`)

> Category: **Classical Ciphers** | Language: **C11**

## Overview

Encrypts an uppercase alphabet with the Trifid cipher: a keyed 3x3x3 cube assigns every letter a layer, row, and column coordinate, and each period-sized block is written as three coordinate rows, transposed, and read back as new triples.

## Complexity Guarantees

| Metric | Asymptotic Bound |
| :--- | :--- |
| **Time Complexity** | `O(n) coordinate transposition over period-sized blocks` |
| **Space Complexity** | `O(27) cube alphabet plus three period-sized coordinate rows` |

## Mathematical & Safety Invariants

- Decryption reverses the coordinate transposition and restores the plaintext.
- The keyed cube is a permutation of the 27-symbol alphabet.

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
