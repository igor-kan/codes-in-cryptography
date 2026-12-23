#ifndef XTEA_FEISTEL_D1223_TYPES_H
#define XTEA_FEISTEL_D1223_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct {
    uint32_t v0;
    uint32_t v1;
} xtea_blk_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} xtea_feistel_d1223_meta_t;

#endif /* XTEA_FEISTEL_D1223_TYPES_H */
