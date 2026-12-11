#ifndef COLUMNAR_TRANSPOSITION_D69_TYPES_H
#define COLUMNAR_TRANSPOSITION_D69_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define COLUMNAR_TRANSPOSITION_D69_MAX_TEXT 128U
#define COLUMNAR_TRANSPOSITION_D69_MAX_COLS 16U
typedef struct {
    size_t cols;
    size_t order[COLUMNAR_TRANSPOSITION_D69_MAX_COLS];
} columnar_transposition_d69_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} columnar_transposition_d69_meta_t;

#endif /* COLUMNAR_TRANSPOSITION_D69_TYPES_H */
