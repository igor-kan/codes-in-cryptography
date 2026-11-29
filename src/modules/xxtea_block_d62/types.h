#ifndef XXTEA_BLOCK_D62_TYPES_H
#define XXTEA_BLOCK_D62_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define XXTEA_DELTA_D62 0x9e3779b9U
typedef struct {
    uint32_t key[4];
} xxtea_key_d62_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} xxtea_block_d62_meta_t;

#endif /* XXTEA_BLOCK_D62_TYPES_H */
