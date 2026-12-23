#ifndef ASCON_PERM_D1223_TYPES_H
#define ASCON_PERM_D1223_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct {
    uint64_t x[5];
} ascon_state_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} ascon_perm_d1223_meta_t;

#endif /* ASCON_PERM_D1223_TYPES_H */
