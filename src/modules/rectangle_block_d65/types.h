#ifndef RECTANGLE_BLOCK_D65_TYPES_H
#define RECTANGLE_BLOCK_D65_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define RECTANGLE_BLOCK_BYTES_D65 8U
#define RECTANGLE_KEY_BYTES_D65 10U
#define RECTANGLE_ROUNDS_D65 25U
typedef struct {
    uint16_t rk[RECTANGLE_ROUNDS_D65];
} rectangle_key_d65_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} rectangle_block_d65_meta_t;

#endif /* RECTANGLE_BLOCK_D65_TYPES_H */
