#ifndef BENALOH_HOMOMORPHIC_D67_TYPES_H
#define BENALOH_HOMOMORPHIC_D67_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define BENALOH_HOMOMORPHIC_D67_MAX_R 97U
typedef struct {
    uint64_t n;
    uint64_t phi;
    uint64_t y;
    uint64_t base;
    uint32_t r;
} benaloh_homomorphic_d67_key_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} benaloh_homomorphic_d67_meta_t;

#endif /* BENALOH_HOMOMORPHIC_D67_TYPES_H */
