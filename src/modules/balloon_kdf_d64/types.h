#ifndef BALLOON_KDF_D64_TYPES_H
#define BALLOON_KDF_D64_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define BALLOON_SCOST_D64 8U
#define BALLOON_TCOST_D64 2U
#define BALLOON_DELTA_D64 3U
#define BALLOON_DIGEST_D64 32U
typedef struct {
    uint64_t state[4];
    uint64_t length;
} balloon_hash_d64_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} balloon_kdf_d64_meta_t;

#endif /* BALLOON_KDF_D64_TYPES_H */
