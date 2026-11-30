# Bifid Periodic Fractionation Cipher (`bifid_period_d63`)

> Category: **Classical Ciphers** | Language: **C11**

## Overview

Encrypts with the Bifid cipher by converting each period block to row and column coordinates, concatenating rows before columns, and reading coordinate pairs back through the 5x5 key square.

## Complexity Guarantees

| Metric | Asymptotic Bound |
| :--- | :--- |
| **Time Complexity** | `O(n) coordinate fractionation per period block` |
| **Space Complexity** | `O(period) coordinate buffers` |

## Mathematical & Safety Invariants

- Decryption regroups the coordinate stream and restores every plaintext block.
- A period of one leaves every normalized letter unchanged.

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
