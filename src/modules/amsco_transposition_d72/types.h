#ifndef AMSCO_TRANSPOSITION_D72_TYPES_H
#define AMSCO_TRANSPOSITION_D72_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define AMSCO_TRANSPOSITION_D72_MAX_TEXT 128U
#define AMSCO_TRANSPOSITION_D72_MAX_KEY 32U
#define AMSCO_TRANSPOSITION_D72_GRID_MAX 192U
typedef struct {
    uint8_t order[AMSCO_TRANSPOSITION_D72_MAX_KEY];
    size_t klen;
    uint8_t ready;
} amsco_transposition_d72_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} amsco_transposition_d72_meta_t;

#endif /* AMSCO_TRANSPOSITION_D72_TYPES_H */
