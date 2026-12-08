#ifndef IDEA_BLOCK_D66_TYPES_H
#define IDEA_BLOCK_D66_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define IDEA_BLOCK_BYTES_D66 8U
#define IDEA_KEY_BYTES_D66 16U
#define IDEA_ROUNDS_D66 8U
#define IDEA_SUBKEYS_D66 52U
typedef struct {
    uint16_t ek[IDEA_SUBKEYS_D66];
} idea_block_d66_key_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} idea_block_d66_meta_t;

#endif /* IDEA_BLOCK_D66_TYPES_H */
