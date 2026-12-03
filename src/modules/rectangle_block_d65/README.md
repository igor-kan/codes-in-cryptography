# RECTANGLE-80 Nibble SPN Lightweight Block Cipher (`rectangle_block_d65`)

> Category: **Block Ciphers** | Language: **C11**

## Overview

Encrypts 64-bit blocks with the RECTANGLE lightweight design: a 4x4 nibble state, a bijective four-bit S-box layer, row-dependent nibble rotations, 25 round-key additions, and an 80-bit key schedule that mixes substituted key nibbles with round constants.

## Complexity Guarantees

| Metric | Asymptotic Bound |
| :--- | :--- |
| **Time Complexity** | `O(25) substitution-permutation rounds per 64-bit block` |
| **Space Complexity** | `O(25) 16-bit round keys plus five-word key state` |

## Mathematical & Safety Invariants

- Decryption reverses the substitution, rotation, and key-addition layers exactly.
- The S-box is a permutation so the substitution layer is invertible on every state.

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
