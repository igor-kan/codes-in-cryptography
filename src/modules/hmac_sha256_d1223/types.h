#ifndef HMAC_SHA256_D1223_TYPES_H
#define HMAC_SHA256_D1223_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct {
    uint8_t tag[32];
} hmac256_tag_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} hmac_sha256_d1223_meta_t;

#endif /* HMAC_SHA256_D1223_TYPES_H */
