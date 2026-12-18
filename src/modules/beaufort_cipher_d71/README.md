# Beaufort Reciprocal Polyalphabetic Cipher (`beaufort_cipher_d71`)

> Category: **Classical Ciphers** | Language: **C11**

## Overview

Subtracts every plaintext letter index from the matching repeating key letter index modulo twenty-six, and because the map is an involution the identical routine recovers the plaintext from the ciphertext with the same key.

## Complexity Guarantees

| Metric | Asymptotic Bound |
| :--- | :--- |
| **Time Complexity** | `O(n) single pass subtracting each message letter from its repeating key letter` |
| **Space Complexity** | `O(k) stored key shifts for k key letters` |

## Mathematical & Safety Invariants

- Encrypting and then decrypting with the same key restores the exact plaintext letters.
- Every transformed letter stays inside the uppercase alphabet range.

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
