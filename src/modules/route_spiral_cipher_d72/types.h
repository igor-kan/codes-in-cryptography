#ifndef ROUTE_SPIRAL_CIPHER_D72_TYPES_H
#define ROUTE_SPIRAL_CIPHER_D72_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define ROUTE_SPIRAL_CIPHER_D72_MAX_TEXT 128U
#define ROUTE_SPIRAL_CIPHER_D72_MAX_COLS 16U
typedef struct {
    uint8_t cols;
    uint8_t ready;
} route_spiral_cipher_d72_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} route_spiral_cipher_d72_meta_t;

#endif /* ROUTE_SPIRAL_CIPHER_D72_TYPES_H */
