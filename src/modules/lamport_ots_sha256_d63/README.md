# Lamport One-Time Signature over SHA-256 (`lamport_ots_sha256_d63`)

> Category: **Digital Signatures** | Language: **C11**

## Overview

Builds a 512-component Lamport one-time key from SHA-256 expansions and signs the 256-bit digest of a message by revealing exactly one secret component per digest bit.

## Complexity Guarantees

| Metric | Asymptotic Bound |
| :--- | :--- |
| **Time Complexity** | `O(512) SHA-256 evaluations per key and signature` |
| **Space Complexity** | `O(16 KB) secret, public, and signature tables` |

## Mathematical & Safety Invariants

- A signature verifies only for the exact message that produced it.
- Replacing any revealed component with a different hash breaks verification.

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
