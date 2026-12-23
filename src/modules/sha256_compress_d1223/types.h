#ifndef SHA256_COMPRESS_D1223_TYPES_H
#define SHA256_COMPRESS_D1223_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct {
    uint32_t h[8];
    uint8_t buf[64];
    uint64_t total_len;
    size_t buf_len;
} sha256_ctx_d1223_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} sha256_compress_d1223_meta_t;

#endif /* SHA256_COMPRESS_D1223_TYPES_H */
