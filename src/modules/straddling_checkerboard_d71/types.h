#ifndef STRADDLING_CHECKERBOARD_D71_TYPES_H
#define STRADDLING_CHECKERBOARD_D71_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define STRADDLING_CHECKERBOARD_D71_MAX_TEXT 128U
#define STRADDLING_CHECKERBOARD_D71_MAX_ENC 256U
#define STRADDLING_CHECKERBOARD_D71_MAX_KEY 64U
typedef struct {
    uint8_t letters[26];
    int8_t top_slot[10];
    uint8_t ready;
} straddling_checkerboard_d71_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} straddling_checkerboard_d71_meta_t;

#endif /* STRADDLING_CHECKERBOARD_D71_TYPES_H */
