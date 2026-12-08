# Blum-Goldwasser Probabilistic Public-Key Bitstream (`blum_goldwasser_d67`)

> Category: **Public-Key Encryption** | Language: **C11**

## Overview

Encrypts byte strings by XORing them with the parity stream of a Blum Blum Shub generator, transmits the terminal squaring state, and recovers the initial seed by inverting the squaring map modulo each secret prime before replaying the stream.

## Complexity Guarantees

| Metric | Asymptotic Bound |
| :--- | :--- |
| **Time Complexity** | `O(log n) modular squarings per keystream bit and per recovered trapdoor root` |
| **Space Complexity** | `O(1) three key words plus one final-state ciphertext word per message` |

## Mathematical & Safety Invariants

- Decrypting an encrypted message restores the exact plaintext bytes.
- Re-running encryption with the same seed reproduces a byte-identical ciphertext and final state.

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
