#ifndef FOURSQUARE_CIPHER_D69_TYPES_H
#define FOURSQUARE_CIPHER_D69_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define FOURSQUARE_CIPHER_D69_MAX_TEXT 128U
#define FOURSQUARE_CIPHER_D69_MAX_KEY 32U
typedef struct {
    char plain[25];
    char left[25];
    char right[25];
} foursquare_cipher_d69_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} foursquare_cipher_d69_meta_t;

#endif /* FOURSQUARE_CIPHER_D69_TYPES_H */
