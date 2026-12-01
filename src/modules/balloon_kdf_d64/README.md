# Balloon Memory-Hard Password Key Derivation (`balloon_kdf_d64`)

> Category: **Key Derivation** | Language: **C11**

## Overview

Derives a 32-byte key from password and salt with the Balloon memory-hard construction: a sequential fill of an eight-slot digest buffer, repeated mixing rounds that read pseudorandom earlier slots, and a final digest, using an internal ARX hash primitive.

## Complexity Guarantees

| Metric | Asymptotic Bound |
| :--- | :--- |
| **Time Complexity** | `O(s_cost * t_cost * delta) hash calls per derivation` |
| **Space Complexity** | `O(s_cost) digest-sized memory buffer` |

## Mathematical & Safety Invariants

- Identical password and salt reproduce the identical derived key.
- Changing either the password or the salt changes the derived key.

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
