#ifndef SIMECK64_BLOCK_D64_TYPES_H
#define SIMECK64_BLOCK_D64_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define SIMECK64_ROUNDS_D64 32U
#define SIMECK64_BLOCK_BYTES_D64 8U
typedef struct {
    uint32_t rk[SIMECK64_ROUNDS_D64];
} simeck64_key_d64_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} simeck64_block_d64_meta_t;

#endif /* SIMECK64_BLOCK_D64_TYPES_H */
