#ifndef VIGENERE_D68_TYPES_H
#define VIGENERE_D68_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define VIGENERE_D68_MAX_KEY 32U
typedef struct {
    uint8_t shift[VIGENERE_D68_MAX_KEY];
    size_t klen;
} vigenere_d68_key_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} vigenere_d68_meta_t;

#endif /* VIGENERE_D68_TYPES_H */
