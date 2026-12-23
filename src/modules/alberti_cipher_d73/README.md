# Alberti Rotating Cipher Disk Substitution (`alberti_cipher_d73`)

> Category: **Classical Ciphers** | Language: **C11**

## Overview

Constructs a keyed 26-letter cipher disk and advances its alignment one sector every configured number of letters, mapping plaintext indices through the rotated disk and subtracting the matching sector offset during decryption.

## Complexity Guarantees

| Metric | Asymptotic Bound |
| :--- | :--- |
| **Time Complexity** | `O(n) keyed disk substitution over n message letters with periodic rotation` |
| **Space Complexity** | `O(1) one 26-letter disk alphabet plus rotation period` |

## Mathematical & Safety Invariants

- Decrypting an encrypted message restores the exact uppercase plaintext letters.
- The disk alignment advances by one sector after each completed period of plaintext letters.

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
