#ifndef HILL_CIPHER_D68_TYPES_H
#define HILL_CIPHER_D68_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define HILL_CIPHER_D68_MAX_TEXT 128U
typedef struct {
    int m[4];
    int inv[4];
} hill_cipher_d68_key_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} hill_cipher_d68_meta_t;

#endif /* HILL_CIPHER_D68_TYPES_H */
