#ifndef BAZERIES_CIPHER_D73_TYPES_H
#define BAZERIES_CIPHER_D73_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define BAZERIES_CIPHER_D73_MAX_TEXT 128U
#define BAZERIES_CIPHER_D73_MAX_ENC 256U
#define BAZERIES_CIPHER_D73_MAX_KEY 32U
#define BAZERIES_CIPHER_D73_MAX_NUM 32U
typedef struct {
    uint8_t sq[25];
    uint8_t pos[25];
    uint8_t num[BAZERIES_CIPHER_D73_MAX_NUM];
    size_t nlen;
    uint8_t ready;
} bazeries_cipher_d73_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} bazeries_cipher_d73_meta_t;

#endif /* BAZERIES_CIPHER_D73_TYPES_H */
