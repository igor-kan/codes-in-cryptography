#ifndef POLY_GF256_MUL_D1224_TYPES_H
#define POLY_GF256_MUL_D1224_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct {
    uint8_t val;
} gf256_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} poly_gf256_mul_d1224_meta_t;

#endif /* POLY_GF256_MUL_D1224_TYPES_H */
