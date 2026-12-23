#ifndef MORBIT_CIPHER_D73_TYPES_H
#define MORBIT_CIPHER_D73_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define MORBIT_CIPHER_D73_MAX_TEXT 64U
#define MORBIT_CIPHER_D73_MAX_ENC 192U
#define MORBIT_CIPHER_D73_MAX_SYM 400U
#define MORBIT_CIPHER_D73_MAX_KEY 32U
typedef struct {
    uint8_t pair_to_digit[9];
    uint8_t digit_to_pair[10];
    uint8_t ready;
} morbit_cipher_d73_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} morbit_cipher_d73_meta_t;

#endif /* MORBIT_CIPHER_D73_TYPES_H */
