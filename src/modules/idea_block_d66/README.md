# IDEA 64-Bit Multiplication-Addition Block Cipher (`idea_block_d66`)

> Category: **Symmetric Ciphers** | Language: **C11**

## Overview

Encrypts 64-bit blocks with the International Data Encryption Algorithm: eight rounds of multiplication modulo 65537, addition modulo 65536, and XOR, tied together by a multiplication-addition structure, a 128-bit key expanded into 52 subkeys by 25-bit rotations, and an output transformation that mixes the middle two words.

## Complexity Guarantees

| Metric | Asymptotic Bound |
| :--- | :--- |
| **Time Complexity** | `O(8) rounds of 16-bit multiplication and addition per 64-bit block` |
| **Space Complexity** | `O(52) 16-bit subkeys plus eight 16-bit work words` |

## Mathematical & Safety Invariants

- Decrypting an encrypted block restores the original plaintext block exactly.
- The standard IDEA key-equals-plaintext test vector maps to the published ciphertext.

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
