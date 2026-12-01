#ifndef HILL_CIPHER_MOD26_D64_TYPES_H
#define HILL_CIPHER_MOD26_D64_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define HILL_DIM_D64 3
typedef struct {
    int32_t mat[HILL_DIM_D64][HILL_DIM_D64];
    int32_t inv[HILL_DIM_D64][HILL_DIM_D64];
    bool ready;
} hill_key_d64_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} hill_cipher_mod26_d64_meta_t;

#endif /* HILL_CIPHER_MOD26_D64_TYPES_H */
