#ifndef CHAUM_PEDERSEN_D67_TYPES_H
#define CHAUM_PEDERSEN_D67_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct {
    uint64_t p;
    uint64_t g;
    uint64_t x;
    uint64_t h;
    uint64_t y;
    uint64_t w;
    uint64_t order;
} chaum_pedersen_d67_key_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} chaum_pedersen_d67_meta_t;

#endif /* CHAUM_PEDERSEN_D67_TYPES_H */
