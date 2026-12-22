#ifndef NIHILIST_CIPHER_D72_TYPES_H
#define NIHILIST_CIPHER_D72_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define NIHILIST_CIPHER_D72_MAX_TEXT 40U
#define NIHILIST_CIPHER_D72_MAX_ENC 120U
#define NIHILIST_CIPHER_D72_MAX_KEY 32U
typedef struct {
    uint8_t key_coord[NIHILIST_CIPHER_D72_MAX_KEY];
    size_t klen;
    uint8_t ready;
} nihilist_cipher_d72_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} nihilist_cipher_d72_meta_t;

#endif /* NIHILIST_CIPHER_D72_TYPES_H */
