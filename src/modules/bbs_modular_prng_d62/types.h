#ifndef BBS_MODULAR_PRNG_D62_TYPES_H
#define BBS_MODULAR_PRNG_D62_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct {
    uint64_t modulus;
    uint64_t state;
} bbs_state_d62_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} bbs_modular_prng_d62_meta_t;

#endif /* BBS_MODULAR_PRNG_D62_TYPES_H */
