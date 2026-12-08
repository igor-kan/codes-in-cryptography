# Goldwasser-Micali Probabilistic Bit Encryption (`goldwasser_micali_d66`)

> Category: **Public-Key Encryption** | Language: **C11**

## Overview

Encrypts one plaintext bit at a time under a Blum integer modulus: a deterministic pseudorandom square is computed for a zero bit, multiplied by the pseudo-residue N-1 for a one bit, and decrypted by evaluating the Legendre symbol of the ciphertext modulo the secret prime.

## Complexity Guarantees

| Metric | Asymptotic Bound |
| :--- | :--- |
| **Time Complexity** | `O(log p) modular squarings per encrypted or decrypted bit` |
| **Space Complexity** | `O(k) ciphertext bytes per encrypted bit plus four key words` |

## Mathematical & Safety Invariants

- Every decrypted bit equals the corresponding plaintext bit.
- Rebuilding the ciphertext with a different random seed changes every block.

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
