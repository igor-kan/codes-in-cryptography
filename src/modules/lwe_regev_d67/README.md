# Regev Learning-With-Errors Bit Encryption (`lwe_regev_d67`)

> Category: **Lattice Cryptography** | Language: **C11**

## Overview

Encrypts a single bit under the learning-with-errors problem: a public matrix and noisy product form the key, encryption selects a random binary row combination and shifts the target by half the modulus, and decryption removes the secret product before rounding.

## Complexity Guarantees

| Metric | Asymptotic Bound |
| :--- | :--- |
| **Time Complexity** | `O(m n) modular accumulation per encryption and O(n) decryption` |
| **Space Complexity** | `O(m n) public matrix words plus O(n) secret bits` |

## Mathematical & Safety Invariants

- Decrypting an encrypted bit recovers the original bit for every randomness seed.
- Re-encrypting with the same randomness reproduces an identical lattice ciphertext.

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
