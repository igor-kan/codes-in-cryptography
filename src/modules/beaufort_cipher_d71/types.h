#ifndef BEAUFORT_CIPHER_D71_TYPES_H
#define BEAUFORT_CIPHER_D71_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define BEAUFORT_CIPHER_D71_MAX_TEXT 128U
#define BEAUFORT_CIPHER_D71_MAX_KEY 32U
typedef struct {
    uint8_t key[BEAUFORT_CIPHER_D71_MAX_KEY];
    size_t klen;
} beaufort_cipher_d71_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} beaufort_cipher_d71_meta_t;

#endif /* BEAUFORT_CIPHER_D71_TYPES_H */
