#ifndef CMAC_AES128_D62_TYPES_H
#define CMAC_AES128_D62_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define CMAC_AES128_BLOCK 16U
typedef struct {
    uint8_t rk[176];
    uint8_t sbox[256];
    uint8_t k1[16];
    uint8_t k2[16];
} cmac_aes128_ctx_d62_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} cmac_aes128_d62_meta_t;

#endif /* CMAC_AES128_D62_TYPES_H */
