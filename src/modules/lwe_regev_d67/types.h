#ifndef LWE_REGEV_D67_TYPES_H
#define LWE_REGEV_D67_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define LWE_REGEV_D67_N 8U
#define LWE_REGEV_D67_M 16U
typedef struct {
    uint32_t q;
    uint32_t a[LWE_REGEV_D67_M][LWE_REGEV_D67_N];
    uint32_t b[LWE_REGEV_D67_M];
    uint8_t s[LWE_REGEV_D67_N];
} lwe_regev_d67_key_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} lwe_regev_d67_meta_t;

#endif /* LWE_REGEV_D67_TYPES_H */
