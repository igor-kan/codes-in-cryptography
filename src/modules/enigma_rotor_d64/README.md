# Enigma Three-Rotor Reflector Cipher Machine (`enigma_rotor_d64`)

> Category: **Classical Machines** | Language: **C11**

## Overview

Models the Enigma cipher machine with three stepping rotors, forward and inverse wiring tables, a reflector involution, and a plugboard, including the double-stepping odometer and the reflection property that no letter maps to itself.

## Complexity Guarantees

| Metric | Asymptotic Bound |
| :--- | :--- |
| **Time Complexity** | `O(1) per character across three rotors plus reflector` |
| **Space Complexity** | `O(26) wiring, inverse, reflector, and plugboard tables` |

## Mathematical & Safety Invariants

- The reflector makes encryption an involution for a fixed rotor state.
- No character ever encrypts to itself under any rotor position.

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
