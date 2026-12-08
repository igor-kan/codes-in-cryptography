# Shrinking Generator LFSR Stream Cipher (`shrinking_generator_d66`)

> Category: **Stream Ciphers** | Language: **C11**

## Overview

Produces a keystream by clocking two maximal-length linear-feedback shift registers in lockstep: a 16-bit register at polynomial x^16 + x^5 + x^3 + x^2 + 1 and a 17-bit register at x^17 + x^3 + 1, emitting the second register's output bit only when the first register outputs a one.

## Complexity Guarantees

| Metric | Asymptotic Bound |
| :--- | :--- |
| **Time Complexity** | `O(1) amortized LFSR clocks per emitted keystream bit` |
| **Space Complexity** | `O(1) two linear-feedback shift-register state words` |

## Mathematical & Safety Invariants

- Two runs seeded with the same key produce byte-identical keystreams.
- XOR encryption followed by XOR decryption restores every plaintext byte.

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
