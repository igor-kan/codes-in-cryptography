#ifndef MIDORI64_BLOCK_D65_TYPES_H
#define MIDORI64_BLOCK_D65_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define MIDORI_BLOCK_NIBBLES_D65 16U
#define MIDORI_KEY_BYTES_D65 16U
#define MIDORI_ROUNDS_D65 16U
typedef struct {
    uint8_t k1[MIDORI_BLOCK_NIBBLES_D65];
    uint8_t w0[MIDORI_BLOCK_NIBBLES_D65];
    uint8_t w1[MIDORI_BLOCK_NIBBLES_D65];
    uint8_t w2[MIDORI_BLOCK_NIBBLES_D65];
    uint8_t w3[MIDORI_BLOCK_NIBBLES_D65];
    uint8_t w4[MIDORI_BLOCK_NIBBLES_D65];
} midori64_key_d65_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} midori64_block_d65_meta_t;

#endif /* MIDORI64_BLOCK_D65_TYPES_H */
