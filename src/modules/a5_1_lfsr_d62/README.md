# A5/1 Three-Register Majority-Clocked Keystream (`a5_1_lfsr_d62`)

> Category: **Stream Ciphers** | Language: **C11**

## Overview

Implements the A5/1 GSM stream cipher with 19/22/23-bit linear feedback registers and majority clocking driven by three stop/go taps.

## Complexity Guarantees

| Metric | Asymptotic Bound |
| :--- | :--- |
| **Time Complexity** | `O(1) per bit after 122 clock key/IV warm-up` |
| **Space Complexity** | `O(1) 64-bit register state` |

## Mathematical & Safety Invariants

- Two states initialized from the same key and frame emit identical keystreams.
- XOR encryption followed by XOR encryption restores the plaintext.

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
