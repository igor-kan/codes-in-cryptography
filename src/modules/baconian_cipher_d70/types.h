#ifndef BACONIAN_CIPHER_D70_TYPES_H
#define BACONIAN_CIPHER_D70_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define BACONIAN_CIPHER_D70_MAX_TEXT 64U
#define BACONIAN_CIPHER_D70_MAX_OUT (BACONIAN_CIPHER_D70_MAX_TEXT * 5U)
typedef struct {
    uint8_t groups;
} baconian_cipher_d70_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} baconian_cipher_d70_meta_t;

#endif /* BACONIAN_CIPHER_D70_TYPES_H */
