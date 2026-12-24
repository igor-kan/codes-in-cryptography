#ifndef SHA512_SCHED_D1224_TYPES_H
#define SHA512_SCHED_D1224_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct {
    uint64_t h[8];
} sha512_st_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} sha512_sched_d1224_meta_t;

#endif /* SHA512_SCHED_D1224_TYPES_H */
