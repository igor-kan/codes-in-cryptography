#ifndef MYSZKOWSKI_TRANSPOSITION_D72_TYPES_H
#define MYSZKOWSKI_TRANSPOSITION_D72_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define MYSZKOWSKI_TRANSPOSITION_D72_MAX_TEXT 128U
#define MYSZKOWSKI_TRANSPOSITION_D72_MAX_KEY 32U
typedef struct {
    uint8_t rank[MYSZKOWSKI_TRANSPOSITION_D72_MAX_KEY];
    size_t klen;
    uint8_t levels;
    uint8_t ready;
} myszkowski_transposition_d72_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} myszkowski_transposition_d72_meta_t;

#endif /* MYSZKOWSKI_TRANSPOSITION_D72_TYPES_H */
