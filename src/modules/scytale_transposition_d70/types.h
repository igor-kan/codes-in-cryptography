#ifndef SCYTALE_TRANSPOSITION_D70_TYPES_H
#define SCYTALE_TRANSPOSITION_D70_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define SCYTALE_TRANSPOSITION_D70_MAX_TEXT 128U
#define SCYTALE_TRANSPOSITION_D70_MAX_COLS 16U
typedef struct {
    size_t cols;
} scytale_transposition_d70_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} scytale_transposition_d70_meta_t;

#endif /* SCYTALE_TRANSPOSITION_D70_TYPES_H */
