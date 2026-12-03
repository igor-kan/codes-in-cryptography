# SM4 32-Round Block Cipher with CTR Stream Mode (`sm4_block_d65`)

> Category: **Symmetric Ciphers** | Language: **C11**

## Overview

Encrypts and decrypts 128-bit blocks with the SM4 unbalanced Feistel network: four 32-bit words, a byte substitution table, an affine linear diffusion map, a 32-entry round-key schedule derived from a 128-bit master key, and a counter-mode stream wrapper over an eight-byte nonce.

## Complexity Guarantees

| Metric | Asymptotic Bound |
| :--- | :--- |
| **Time Complexity** | `O(32) keyed rounds per 128-bit block` |
| **Space Complexity** | `O(32) round-key words plus 16-byte workspace` |

## Mathematical & Safety Invariants

- Decrypting an encrypted block restores the original plaintext block exactly.
- The standard SM4 key-equals-plaintext test vector maps to the published ciphertext.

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
