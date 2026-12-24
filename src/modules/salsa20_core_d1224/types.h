#ifndef SALSA20_CORE_D1224_TYPES_H
#define SALSA20_CORE_D1224_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct {
    uint32_t w[16];
} salsa20_blk_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} salsa20_core_d1224_meta_t;

#endif /* SALSA20_CORE_D1224_TYPES_H */
