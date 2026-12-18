#ifndef AUTOKEY_CIPHER_D71_TYPES_H
#define AUTOKEY_CIPHER_D71_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define AUTOKEY_CIPHER_D71_MAX_TEXT 128U
#define AUTOKEY_CIPHER_D71_MAX_KEY 32U
typedef struct {
    uint8_t key[AUTOKEY_CIPHER_D71_MAX_KEY];
    size_t klen;
} autokey_cipher_d71_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} autokey_cipher_d71_meta_t;

#endif /* AUTOKEY_CIPHER_D71_TYPES_H */
