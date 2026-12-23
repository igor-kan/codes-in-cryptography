#ifndef SHAMIR_GF257_D1223_TYPES_H
#define SHAMIR_GF257_D1223_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define SSS_P 257
typedef struct {
    int x;
    int y;
} sss_share_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} shamir_gf257_d1223_meta_t;

#endif /* SHAMIR_GF257_D1223_TYPES_H */
