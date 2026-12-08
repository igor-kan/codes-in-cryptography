# Chaum RSA Blind Digital Signature (`blind_signature_d67`)

> Category: **Digital Signatures** | Language: **C11**

## Overview

Implements Chaum's blind RSA signature: the signer exponentiates a message that was first multiplied by a random blinding power, the recipient removes the blinding factor from the raw signature, and the resulting value verifies as an ordinary RSA signature without the signer learning the message.

## Complexity Guarantees

| Metric | Asymptotic Bound |
| :--- | :--- |
| **Time Complexity** | `O(log n) modular multiplications per blinding, signing, unblinding, and verification` |
| **Space Complexity** | `O(1) four key words plus one blinded and one unblinded value` |

## Mathematical & Safety Invariants

- Unblinding a blind-signed message yields a signature that verifies against the original message.
- The same signature fails to verify against any different message value.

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
