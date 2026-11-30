# GOST 28147-89 32-Round Feistel Block Cipher (`gost28147_feistel_d63`)

> Category: **Block Ciphers** | Language: **C11**

## Overview

Encrypts 64-bit blocks with the GOST 28147-89 Feistel network: a 32-bit modular key addition, eight nibble substitutions, an 11-bit rotation, and a 32-round key order that ends in reverse key sequence.

## Complexity Guarantees

| Metric | Asymptotic Bound |
| :--- | :--- |
| **Time Complexity** | `O(32) round functions per 64-bit block` |
| **Space Complexity** | `O(1) 32-word expanded round-key schedule` |

## Mathematical & Safety Invariants

- Decryption with the reverse round-key order restores every ciphertext block.
- Encryption is a bijection on 64-bit blocks for every fixed key.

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
