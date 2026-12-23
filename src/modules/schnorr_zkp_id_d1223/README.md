# Fiat-Shamir Non-Interactive Schnorr Proof of Discrete Log (`schnorr_zkp_id_d1223`)

> Category: **Zero-Knowledge Proofs** | Language: **C11**

## Overview

Generates and verifies non-interactive Schnorr ZKP tuples (R, s) proving knowledge of secret x where y = g^x mod p without revealing x.

## Complexity Guarantees

| Metric | Asymptotic Bound |
| :--- | :--- |
| **Time Complexity** | `O(log P) commit, challenge hash, response, and verification` |
| **Space Complexity** | `O(1)` |

## Mathematical & Safety Invariants

- Honest prover transcript satisfies g^s == R * y^c mod p; tampered response fails.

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
