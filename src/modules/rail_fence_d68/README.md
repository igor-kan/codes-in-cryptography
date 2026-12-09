# Rail Fence Zigzag Transposition Cipher (`rail_fence_d68`)

> Category: **Classical Ciphers** | Language: **C11**

## Overview

Arranges message symbols on r zigzag rails, walking down and then back up through a period of 2(r-1) positions, and reads the rails in order to form the ciphertext; decryption recomputes each position's rail and scatters the ciphertext back into the original zigzag order.

## Complexity Guarantees

| Metric | Asymptotic Bound |
| :--- | :--- |
| **Time Complexity** | `O(r n) scanning to place or recover symbols across r rails` |
| **Space Complexity** | `O(n) output buffer for an n-symbol message` |

## Mathematical & Safety Invariants

- Decrypting an encrypted message restores the exact plaintext sequence.
- The per-position rail assignment repeats with period 2(r-1).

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
