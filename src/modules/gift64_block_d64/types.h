#ifndef GIFT64_BLOCK_D64_TYPES_H
#define GIFT64_BLOCK_D64_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define GIFT64_ROUNDS_D64 28U
#define GIFT64_BLOCK_BYTES_D64 8U
typedef struct {
    uint64_t rk[GIFT64_ROUNDS_D64];
} gift64_key_d64_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} gift64_block_d64_meta_t;

#endif /* GIFT64_BLOCK_D64_TYPES_H */
