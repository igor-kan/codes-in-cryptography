#ifndef AFFINE_CIPHER_D69_TYPES_H
#define AFFINE_CIPHER_D69_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define AFFINE_CIPHER_D69_MAX_TEXT 256U
typedef struct {
    int a;
    int b;
    int inv;
} affine_cipher_d69_key_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} affine_cipher_d69_meta_t;

#endif /* AFFINE_CIPHER_D69_TYPES_H */
