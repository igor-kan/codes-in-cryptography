# Guillou-Quisquater Zero-Knowledge Signature (`guillou_quisquater_d66`)

> Category: **Digital Signatures** | Language: **C11**

## Overview

Implements the Guillou-Quisquater identification scheme as a Fiat-Shamir signature over a composite modulus: the signer proves knowledge of an e-th root of the public value by raising a random commitment, hashing the message and commitment into a challenge, and returning a blinded response that the verifier checks with one exponentiation pair.

## Complexity Guarantees

| Metric | Asymptotic Bound |
| :--- | :--- |
| **Time Complexity** | `O(log e) modular multiplications per signature and verification` |
| **Space Complexity** | `O(k) byte modulus plus secret, public, and challenge integers` |

## Mathematical & Safety Invariants

- A signature produced from the private root verifies against the public value.
- Changing the message or the response makes verification fail.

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
