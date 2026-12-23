#ifndef SCHNORR_ZKP_ID_D1223_TYPES_H
#define SCHNORR_ZKP_ID_D1223_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define ZKP_P 4294967087ULL
#define ZKP_Q 2147483543ULL
#define ZKP_G 4ULL
typedef struct {
    uint64_t R;
    uint64_t s;
} schnorr_pf_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} schnorr_zkp_id_d1223_meta_t;

#endif /* SCHNORR_ZKP_ID_D1223_TYPES_H */
