#ifndef PORTA_CIPHER_D69_TYPES_H
#define PORTA_CIPHER_D69_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define PORTA_CIPHER_D69_MAX_TEXT 128U
#define PORTA_CIPHER_D69_MAX_KEY 32U
typedef struct {
    uint8_t group[PORTA_CIPHER_D69_MAX_KEY];
    size_t klen;
} porta_cipher_d69_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} porta_cipher_d69_meta_t;

#endif /* PORTA_CIPHER_D69_TYPES_H */
