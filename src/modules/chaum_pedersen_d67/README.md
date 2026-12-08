# Chaum-Pedersen Proof of Equal Discrete Logarithms (`chaum_pedersen_d67`)

> Category: **Zero-Knowledge Proofs** | Language: **C11**

## Overview

Proves in zero knowledge that two group elements share the same discrete logarithm with respect to two generators: the prover commits to a random exponent, answers a challenge by adding the secret multiple, and the verifier checks two exponentiation identities that must hold simultaneously.

## Complexity Guarantees

| Metric | Asymptotic Bound |
| :--- | :--- |
| **Time Complexity** | `O(log p) modular exponentiations for proving and for verifying` |
| **Space Complexity** | `O(1) six group words plus one exponent per proof` |

## Mathematical & Safety Invariants

- An honest proof built from the witness always verifies for the supplied challenge.
- Altering the response exponent makes the two verification identities fail.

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
