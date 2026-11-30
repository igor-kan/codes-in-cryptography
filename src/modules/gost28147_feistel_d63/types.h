#ifndef GOST28147_FEISTEL_D63_TYPES_H
#define GOST28147_FEISTEL_D63_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define GOST_ROUNDS_D63 32U
#define GOST_BLOCK_BYTES_D63 8U
typedef struct {
    uint32_t rk[GOST_ROUNDS_D63];
} gost28147_key_d63_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} gost28147_feistel_d63_meta_t;

#endif /* GOST28147_FEISTEL_D63_TYPES_H */
