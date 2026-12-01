# SIMECK64 ARX Lightweight Block Cipher (`simeck64_block_d64`)

> Category: **Block Ciphers** | Language: **C11**

## Overview

Encrypts 64-bit blocks with the SIMECK ARX design: a 32-round Feistel-like structure over two 32-bit words using the rotate-one and rotate-five AND/XOR round function, a four-word expanding key schedule, and a counter-mode stream wrapper.

## Complexity Guarantees

| Metric | Asymptotic Bound |
| :--- | :--- |
| **Time Complexity** | `O(32) rounds of 32-bit add-rotate-xor per 64-bit block` |
| **Space Complexity** | `O(32) 32-bit round keys and four-word key state` |

## Mathematical & Safety Invariants

- Decryption with reversed round keys restores every ciphertext block.
- The round function is a bijection for each fixed round key.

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
