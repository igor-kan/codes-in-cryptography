#ifndef GOLDWASSER_MICALI_D66_TYPES_H
#define GOLDWASSER_MICALI_D66_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define GOLDWASSER_MICALI_MAX_BITS_D66 64U
typedef struct {
    uint64_t n;
    uint64_t p;
    uint64_t q;
    uint64_t z;
    size_t k;
} goldwasser_micali_d66_key_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} goldwasser_micali_d66_meta_t;

#endif /* GOLDWASSER_MICALI_D66_TYPES_H */
