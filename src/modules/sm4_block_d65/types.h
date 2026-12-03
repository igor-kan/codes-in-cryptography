#ifndef SM4_BLOCK_D65_TYPES_H
#define SM4_BLOCK_D65_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define SM4_BLOCK_BYTES_D65 16U
#define SM4_KEY_BYTES_D65 16U
#define SM4_ROUNDS_D65 32U
typedef struct {
    uint32_t rk[SM4_ROUNDS_D65];
} sm4_key_d65_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} sm4_block_d65_meta_t;

#endif /* SM4_BLOCK_D65_TYPES_H */
