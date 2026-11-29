#ifndef MD4_DIGEST_D62_TYPES_H
#define MD4_DIGEST_D62_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct {
    uint32_t h[4];
    uint64_t total;
    uint8_t buf[64];
} md4_ctx_d62_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} md4_digest_d62_meta_t;

#endif /* MD4_DIGEST_D62_TYPES_H */
