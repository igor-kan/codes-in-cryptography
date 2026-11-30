#ifndef BIFID_PERIOD_D63_TYPES_H
#define BIFID_PERIOD_D63_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define BIFID_SIDE_D63 5U
#define BIFID_MAX_BLOCK_D63 256U
typedef struct {
    char grid[BIFID_SIDE_D63 * BIFID_SIDE_D63];
} bifid_square_d63_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} bifid_period_d63_meta_t;

#endif /* BIFID_PERIOD_D63_TYPES_H */
