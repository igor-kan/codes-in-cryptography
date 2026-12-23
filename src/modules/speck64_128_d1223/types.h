#ifndef SPECK64_128_D1223_TYPES_H
#define SPECK64_128_D1223_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct {
    uint32_t rk[27];
} speck64_sched_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} speck64_128_d1223_meta_t;

#endif /* SPECK64_128_D1223_TYPES_H */
