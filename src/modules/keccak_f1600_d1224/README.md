# SHA-3 Keccak-f[1600] 24-Round Sponge Permutation (`keccak_f1600_d1224`)

> Category: **Sponge Functions** | Language: **C11**

## Overview

Executes the complete FIPS 202 Keccak-f[1600] permutation over 25 uint64 lanes with standard rotation offsets and round constants.

## Complexity Guarantees

| Metric | Asymptotic Bound |
| :--- | :--- |
| **Time Complexity** | `O(1) 24-round theta/rho/pi/chi/iota 5x5x64 permutation` |
| **Space Complexity** | `O(1)` |

## Mathematical & Safety Invariants

- Matches full 24-round Keccak-f[1600] diffusion from zero initial state.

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
