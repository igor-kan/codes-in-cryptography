#ifndef A5_1_LFSR_D62_TYPES_H
#define A5_1_LFSR_D62_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define A5_1_R1_BITS 19U
#define A5_1_R2_BITS 22U
#define A5_1_R3_BITS 23U
typedef struct {
    uint32_t r1;
    uint32_t r2;
    uint32_t r3;
} a5_1_state_d62_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} a5_1_lfsr_d62_meta_t;

#endif /* A5_1_LFSR_D62_TYPES_H */
