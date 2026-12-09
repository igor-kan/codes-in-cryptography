# Balanced Feistel Network Block Cipher (`feistel_network_d68`)

> Category: **Symmetric Ciphers** | Language: **C11**

## Overview

Splits a 64-bit block into two 32-bit halves and iterates a balanced Feistel ladder in which each round swaps the halves and mixes one half through a keyed nonlinear round function; because every round is an involution around the swap, applying the rounds in reverse order with the same subkeys restores the input block.

## Complexity Guarantees

| Metric | Asymptotic Bound |
| :--- | :--- |
| **Time Complexity** | `O(r) round-function evaluations for r Feistel rounds` |
| **Space Complexity** | `O(1) eight round keys plus two 32-bit halves` |

## Mathematical & Safety Invariants

- Decrypting an encrypted block restores the original 64-bit block.
- Changing any round subkey changes the resulting ciphertext block.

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
