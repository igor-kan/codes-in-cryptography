#ifndef SM3_HASH_D65_TYPES_H
#define SM3_HASH_D65_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define SM3_BLOCK_D65 64U
#define SM3_DIGEST_D65 32U
typedef struct {
    uint32_t v[8];
    uint8_t buf[SM3_BLOCK_D65];
    size_t buflen;
    uint64_t total;
} sm3_ctx_d65_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} sm3_hash_d65_meta_t;

#endif /* SM3_HASH_D65_TYPES_H */
