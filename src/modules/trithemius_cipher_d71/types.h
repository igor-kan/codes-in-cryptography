#ifndef TRITHEMIUS_CIPHER_D71_TYPES_H
#define TRITHEMIUS_CIPHER_D71_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define TRITHEMIUS_CIPHER_D71_MAX_TEXT 128U
typedef struct {
    uint8_t start;
} trithemius_cipher_d71_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} trithemius_cipher_d71_meta_t;

#endif /* TRITHEMIUS_CIPHER_D71_TYPES_H */
