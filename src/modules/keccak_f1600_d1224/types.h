#ifndef KECCAK_F1600_D1224_TYPES_H
#define KECCAK_F1600_D1224_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct {
    uint64_t lane[25];
} keccak_st_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} keccak_f1600_d1224_meta_t;

#endif /* KECCAK_F1600_D1224_TYPES_H */
