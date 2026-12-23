#ifndef ALBERTI_CIPHER_D73_TYPES_H
#define ALBERTI_CIPHER_D73_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define ALBERTI_CIPHER_D73_MAX_TEXT 128U
#define ALBERTI_CIPHER_D73_MAX_KEY 32U
#define ALBERTI_CIPHER_D73_MAX_PERIOD 32U
typedef struct {
    uint8_t disk[26];
    size_t period;
    uint8_t ready;
} alberti_cipher_d73_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} alberti_cipher_d73_meta_t;

#endif /* ALBERTI_CIPHER_D73_TYPES_H */
