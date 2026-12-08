#ifndef BLUM_GOLDWASSER_D67_TYPES_H
#define BLUM_GOLDWASSER_D67_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct {
    uint64_t n;
    uint64_t p;
    uint64_t q;
} blum_goldwasser_d67_key_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} blum_goldwasser_d67_meta_t;

#endif /* BLUM_GOLDWASSER_D67_TYPES_H */
