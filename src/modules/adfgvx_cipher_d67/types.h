#ifndef ADFGVX_CIPHER_D67_TYPES_H
#define ADFGVX_CIPHER_D67_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define ADFGVX_CIPHER_D67_MAX_KEY 64U
#define ADFGVX_CIPHER_D67_MAX_INPUT 128U
#define ADFGVX_CIPHER_D67_MAX_CHARS (ADFGVX_CIPHER_D67_MAX_INPUT * 2U)
typedef struct {
    char square[36];
    int16_t map[256];
    char labels[6];
    size_t period;
    char key[ADFGVX_CIPHER_D67_MAX_KEY];
    uint8_t order[ADFGVX_CIPHER_D67_MAX_KEY];
} adfgvx_cipher_d67_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} adfgvx_cipher_d67_meta_t;

#endif /* ADFGVX_CIPHER_D67_TYPES_H */
