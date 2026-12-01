# GIFT-64 Nibble Substitution-Permutation Block Cipher (`gift64_block_d64`)

> Category: **Block Ciphers** | Language: **C11**

## Overview

Encrypts 64-bit blocks with a 28-round nibble substitution-permutation network: a four-bit S-box layer, a bijective bit-permutation diffusion layer, key addition, and per-round constants, with an inverse path for decryption and a counter-mode stream wrapper.

## Complexity Guarantees

| Metric | Asymptotic Bound |
| :--- | :--- |
| **Time Complexity** | `O(28) round layers per 64-bit block` |
| **Space Complexity** | `O(28) 64-bit round-key schedule` |

## Mathematical & Safety Invariants

- Decrypting an encrypted block restores the original plaintext block.
- The bit-permutation layer is a bijection on the 64-bit state.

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
