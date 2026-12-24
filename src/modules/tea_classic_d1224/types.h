#ifndef TEA_CLASSIC_D1224_TYPES_H
#define TEA_CLASSIC_D1224_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct {
    uint32_t lo;
    uint32_t hi;
} tea_blk_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} tea_classic_d1224_meta_t;

#endif /* TEA_CLASSIC_D1224_TYPES_H */
