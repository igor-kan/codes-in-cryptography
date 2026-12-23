#ifndef PHILLIPS_CIPHER_D73_TYPES_H
#define PHILLIPS_CIPHER_D73_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define PHILLIPS_CIPHER_D73_MAX_TEXT 128U
#define PHILLIPS_CIPHER_D73_MAX_KEY 64U
typedef struct {
    uint8_t table[8][26];
    uint8_t ready;
} phillips_cipher_d73_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} phillips_cipher_d73_meta_t;

#endif /* PHILLIPS_CIPHER_D73_TYPES_H */
