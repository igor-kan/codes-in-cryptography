#ifndef ISAAC_CSPRNG_D63_TYPES_H
#define ISAAC_CSPRNG_D63_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define ISAAC_WORDS_D63 256U
typedef struct {
    uint32_t mm[ISAAC_WORDS_D63];
    uint32_t rsl[ISAAC_WORDS_D63];
    uint32_t aa;
    uint32_t bb;
    uint32_t cc;
    uint32_t count;
} isaac_state_d63_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} isaac_csprng_d63_meta_t;

#endif /* ISAAC_CSPRNG_D63_TYPES_H */
