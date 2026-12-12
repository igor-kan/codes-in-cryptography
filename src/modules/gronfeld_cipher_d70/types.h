#ifndef GRONFELD_CIPHER_D70_TYPES_H
#define GRONFELD_CIPHER_D70_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define GRONFELD_CIPHER_D70_MAX_TEXT 128U
#define GRONFELD_CIPHER_D70_MAX_KEY 32U
typedef struct {
    uint8_t shifts[GRONFELD_CIPHER_D70_MAX_KEY];
    size_t klen;
} gronfeld_cipher_d70_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} gronfeld_cipher_d70_meta_t;

#endif /* GRONFELD_CIPHER_D70_TYPES_H */
