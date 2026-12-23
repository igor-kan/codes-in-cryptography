# NIST SP 800-232 Ascon-p 320-Bit 12-Round Permutation (`ascon_perm_d1223`)

> Category: **Lightweight Cryptography** | Language: **C11**

## Overview

Executes the 320-bit Ascon-p12 cryptographic sponge permutation (round constant addition, 5-bit Chi S-box, and circular linear diffusion layer).

## Complexity Guarantees

| Metric | Asymptotic Bound |
| :--- | :--- |
| **Time Complexity** | `O(1) 5-lane bit-sliced S-box and linear diffusion` |
| **Space Complexity** | `O(1)` |

## Mathematical & Safety Invariants

- Distinct single-bit input perturbations diffuse across all five 64-bit state lanes.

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
