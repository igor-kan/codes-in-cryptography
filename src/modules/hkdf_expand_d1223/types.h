#ifndef HKDF_EXPAND_D1223_TYPES_H
#define HKDF_EXPAND_D1223_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct {
    uint64_t lo;
    uint64_t hi;
} kdf_prk_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} hkdf_expand_d1223_meta_t;

#endif /* HKDF_EXPAND_D1223_TYPES_H */
