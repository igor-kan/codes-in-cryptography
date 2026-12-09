#ifndef ELGAMAL_D68_TYPES_H
#define ELGAMAL_D68_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct {
    uint64_t p;
    uint64_t g;
    uint64_t h;
    uint64_t x;
} elgamal_d68_key_t;
typedef struct {
    uint64_t c1;
    uint64_t c2;
} elgamal_d68_cipher_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} elgamal_d68_meta_t;

#endif /* ELGAMAL_D68_TYPES_H */
