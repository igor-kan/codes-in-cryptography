# Jefferson M-94 Multi-Disk Rotating Cylinder Cipher (`jefferson_disk_d73`)

> Category: **Classical Ciphers** | Language: **C11**

## Overview

Simulates a Jefferson disk cylinder whose keyed alphabets step by disk index on every block, mapping each plaintext letter through its disk with a per-block rotation advance and undoing the exact disk offset during decryption.

## Complexity Guarantees

| Metric | Asymptotic Bound |
| :--- | :--- |
| **Time Complexity** | `O(n) per-letter keyed disk substitution over n message letters with block stepping` |
| **Space Complexity** | `O(1) one keyed alphabet plus disk count and offset` |

## Mathematical & Safety Invariants

- Decrypting an encrypted message restores the exact uppercase plaintext letters.
- Disk index cycles modulo the configured disk count and each completed block advances all alignments.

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
