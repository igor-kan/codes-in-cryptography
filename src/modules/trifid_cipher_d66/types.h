#ifndef TRIFID_CIPHER_D66_TYPES_H
#define TRIFID_CIPHER_D66_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define TRIFID_CIPHER_ALPHABET_D66 27U
#define TRIFID_CIPHER_MAX_PERIOD_D66 64U
typedef struct {
    char cube[TRIFID_CIPHER_ALPHABET_D66];
    int16_t map[256];
    size_t period;
} trifid_cipher_d66_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} trifid_cipher_d66_meta_t;

#endif /* TRIFID_CIPHER_D66_TYPES_H */
