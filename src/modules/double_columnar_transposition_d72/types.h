#ifndef DOUBLE_COLUMNAR_TRANSPOSITION_D72_TYPES_H
#define DOUBLE_COLUMNAR_TRANSPOSITION_D72_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define DOUBLE_COLUMNAR_TRANSPOSITION_D72_MAX_TEXT 128U
#define DOUBLE_COLUMNAR_TRANSPOSITION_D72_MAX_KEY 32U
typedef struct {
    uint8_t order1[DOUBLE_COLUMNAR_TRANSPOSITION_D72_MAX_KEY];
    uint8_t order2[DOUBLE_COLUMNAR_TRANSPOSITION_D72_MAX_KEY];
    size_t klen1;
    size_t klen2;
    uint8_t ready;
} double_columnar_transposition_d72_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} double_columnar_transposition_d72_meta_t;

#endif /* DOUBLE_COLUMNAR_TRANSPOSITION_D72_TYPES_H */
