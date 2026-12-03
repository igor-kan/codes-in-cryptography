# Midori64 Binary-MDS Nibble Block Cipher (`midori64_block_d65`)

> Category: **Block Ciphers** | Language: **C11**

## Overview

Encrypts 64-bit blocks with a Midori-style substitution-permutation network: a 4x4 nibble state, a bijective four-bit S-box layer, a fixed cell shuffle, an involutive binary MDS mix over all four columns, a constant round key, and five whitening keys derived from the 128-bit master key.

## Complexity Guarantees

| Metric | Asymptotic Bound |
| :--- | :--- |
| **Time Complexity** | `O(16) substitution, shuffle, and involutive MDS layers per 64-bit block` |
| **Space Complexity** | `O(16) nibbles of round-key and whitening material` |

## Mathematical & Safety Invariants

- The binary MDS mix layer is an involution so it serves as its own inverse.
- Decryption applies inverse shuffle and inverse substitution to restore plaintext exactly.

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
