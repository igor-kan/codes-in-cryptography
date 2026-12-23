# Domain-Separated Extract-and-Expand Key Derivation Function (`hkdf_expand_d1223`)

> Category: **Key Derivation** | Language: **C11**

## Overview

Models HKDF extract (PRK = F(salt, IKM)) and expand (T_i = F(PRK, T_{i-1} || info || i)) enforcing strict domain separation across info labels.

## Complexity Guarantees

| Metric | Asymptotic Bound |
| :--- | :--- |
| **Time Complexity** | `O(L) counter-chained ARX PRF block expansion` |
| **Space Complexity** | `O(1)` |

## Mathematical & Safety Invariants

- Distinct info labels yield completely independent derived output keys.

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
