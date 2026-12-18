# Plaintext Autokey Polyalphabetic Cipher (`autokey_cipher_d71`)

> Category: **Classical Ciphers** | Language: **C11**

## Overview

Encrypts each principal letter by shifting it with a repeating key whose stream is extended by the plaintext letters already consumed, and decrypts by rebuilding that same stream from the recovered plaintext so the cipher is self-synchronizing after the seed key.

## Complexity Guarantees

| Metric | Asymptotic Bound |
| :--- | :--- |
| **Time Complexity** | `O(n) single pass over n message letters with the key extended by plaintext` |
| **Space Complexity** | `O(k) stored key shifts for k key letters` |

## Mathematical & Safety Invariants

- Decrypting an encrypted message restores the exact uppercase plaintext letters.
- Every keystream stage uses either a seed key letter or a previously recovered plaintext letter.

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
