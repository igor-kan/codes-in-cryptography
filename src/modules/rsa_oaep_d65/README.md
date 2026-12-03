# RSA-OAEP Optimal Asymmetric Encryption Padding Demo (`rsa_oaep_d65`)

> Category: **Public-Key Encryption** | Language: **C11**

## Overview

Implements a self-contained RSA-OAEP encryption scheme over a 64-bit modulus: extended-Euclid key generation, square-and-multiply modular exponentiation, a two-byte FNV-avalanche hash, MGF1 mask generation, and the two-round Feistel padding that rejects malformed ciphertexts.

## Complexity Guarantees

| Metric | Asymptotic Bound |
| :--- | :--- |
| **Time Complexity** | `O(log d) modular squarings for decryption plus O(k) mask generation` |
| **Space Complexity** | `O(k) message representative, seed, and hash buffers` |

## Mathematical & Safety Invariants

- Decrypting a valid ciphertext recovers the original message bytes.
- Tampered ciphertexts fail the OAEP label-hash and separator checks.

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
