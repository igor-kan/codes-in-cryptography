#ifndef BLAKE2S_ROUND_D1224_TYPES_H
#define BLAKE2S_ROUND_D1224_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct {
    uint32_t h[8];
} blake2s_state_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} blake2s_round_d1224_meta_t;

#endif /* BLAKE2S_ROUND_D1224_TYPES_H */
