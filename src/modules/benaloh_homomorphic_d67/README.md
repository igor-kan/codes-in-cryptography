# Benaloh Additive Homomorphic Probabilistic Encryption (`benaloh_homomorphic_d67`)

> Category: **Homomorphic Encryption** | Language: **C11**

## Overview

Encrypts small messages modulo a prime block size r under a Benaloh modulus n = p q: a message is raised into the order-r subgroup and blinded by a random r-th power, decryption strips the randomizer with Euler's totient, and multiplying ciphertexts adds the underlying plaintexts modulo r.

## Complexity Guarantees

| Metric | Asymptotic Bound |
| :--- | :--- |
| **Time Complexity** | `O(log n) modular squarings per encryption and O(r) decryption lookups` |
| **Space Complexity** | `O(1) three-word public key plus one 64-bit ciphertext` |

## Mathematical & Safety Invariants

- Decrypting an encrypted message recovers the original residue modulo r.
- The product of two ciphertexts decrypts to the sum of the two messages modulo r.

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
