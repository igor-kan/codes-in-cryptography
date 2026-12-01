#ifndef GROESTL256_HASH_D64_TYPES_H
#define GROESTL256_HASH_D64_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define GROESTL_BLOCK_D64 64U
#define GROESTL_DIGEST_D64 32U
typedef struct {
    uint8_t h[GROESTL_BLOCK_D64];
    uint8_t buf[GROESTL_BLOCK_D64];
    size_t buflen;
    uint64_t total;
} groestl256_ctx_d64_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} groestl256_hash_d64_meta_t;

#endif /* GROESTL256_HASH_D64_TYPES_H */
