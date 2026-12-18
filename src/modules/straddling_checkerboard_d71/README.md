# Keyed Straddling Checkerboard Encoder (`straddling_checkerboard_d71`)

> Category: **Classical Ciphers** | Language: **C11**

## Overview

Builds a keyed twenty-six-letter alphabet from a keyword and maps the first eight letters to single top-row digits while the remaining letters occupy two marker rows, producing variable-length digit strings that decode unambiguously by expanding marker digits before looking up each slot.

## Complexity Guarantees

| Metric | Asymptotic Bound |
| :--- | :--- |
| **Time Complexity** | `O(n) substitution of n letters into variable one- or two-digit codes` |
| **Space Complexity** | `O(26) keyed alphabet table plus ten top-row markers` |

## Mathematical & Safety Invariants

- Decoding an encoded message restores the exact uppercase plaintext letters.
- Every encoded character is a decimal digit and marker rows only emit valid column digits.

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
