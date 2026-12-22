#ifndef TWO_SQUARE_CIPHER_D72_TYPES_H
#define TWO_SQUARE_CIPHER_D72_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define TWO_SQUARE_CIPHER_D72_MAX_TEXT 128U
#define TWO_SQUARE_CIPHER_D72_MAX_KEY 64U
typedef struct {
    uint8_t sq1[25];
    uint8_t sq2[25];
    uint8_t pos1[25];
    uint8_t pos2[25];
    uint8_t ready;
} two_square_cipher_d72_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} two_square_cipher_d72_meta_t;

#endif /* TWO_SQUARE_CIPHER_D72_TYPES_H */
