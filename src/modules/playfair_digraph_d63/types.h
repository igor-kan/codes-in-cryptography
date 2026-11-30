#ifndef PLAYFAIR_DIGRAPH_D63_TYPES_H
#define PLAYFAIR_DIGRAPH_D63_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define PLAYFAIR_SIDE_D63 5U
#define PLAYFAIR_CELLS_D63 25U
typedef struct {
    char grid[PLAYFAIR_CELLS_D63];
} playfair_square_d63_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} playfair_digraph_d63_meta_t;

#endif /* PLAYFAIR_DIGRAPH_D63_TYPES_H */
