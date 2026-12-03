#ifndef WINTERNITZ_OTS_D65_TYPES_H
#define WINTERNITZ_OTS_D65_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define WOTS_LEN_D65 18U
#define WOTS_N_D65 32U
typedef struct {
    uint8_t sk[WOTS_LEN_D65][WOTS_N_D65];
    uint8_t pk[WOTS_LEN_D65][WOTS_N_D65];
} wots_key_d65_t;
typedef uint8_t wots_sig_d65_t[WOTS_LEN_D65][WOTS_N_D65];

typedef struct {
    uint32_t version;
    uint32_t flags;
} winternitz_ots_d65_meta_t;

#endif /* WINTERNITZ_OTS_D65_TYPES_H */
