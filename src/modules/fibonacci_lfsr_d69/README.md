# Fibonacci LFSR Keystream Generator (`fibonacci_lfsr_d69`)

> Category: **Stream Ciphers** | Language: **C11**

## Overview

Generates a pseudorandom keystream from a 16-bit Fibonacci linear feedback shift register: the parity of the tap-masked state bit becomes the incoming bit while the outgoing high bit becomes one keystream bit, and eight such steps form one XOR key byte.

## Complexity Guarantees

| Metric | Asymptotic Bound |
| :--- | :--- |
| **Time Complexity** | `O(n) bit steps for an n-byte keystream` |
| **Space Complexity** | `O(1) 16-bit state plus a tap mask` |

## Mathematical & Safety Invariants

- Two registers seeded identically produce byte-identical keystreams.
- XOR-ing then re-initializing with the same seed restores the original bytes.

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
