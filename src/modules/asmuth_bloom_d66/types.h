#ifndef ASMUTH_BLOOM_D66_TYPES_H
#define ASMUTH_BLOOM_D66_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define ASMUTH_BLOOM_N_D66 5U
#define ASMUTH_BLOOM_T_D66 3U
#define ASMUTH_BLOOM_M0_D66 257U
typedef struct {
    uint32_t moduli[ASMUTH_BLOOM_N_D66];
    uint32_t m0;
    uint32_t threshold;
    uint32_t n;
} asmuth_bloom_d66_params_t;
typedef struct {
    uint32_t share[ASMUTH_BLOOM_N_D66];
    uint32_t n;
} asmuth_bloom_d66_shares_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} asmuth_bloom_d66_meta_t;

#endif /* ASMUTH_BLOOM_D66_TYPES_H */
