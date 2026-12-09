#ifndef MILLER_RABIN_D68_TYPES_H
#define MILLER_RABIN_D68_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define MILLER_RABIN_D68_MAX_BASES 12U
typedef struct {
    uint32_t rounds;
    uint64_t bases[MILLER_RABIN_D68_MAX_BASES];
} miller_rabin_d68_ctx_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} miller_rabin_d68_meta_t;

#endif /* MILLER_RABIN_D68_TYPES_H */
