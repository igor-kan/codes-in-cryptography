#ifndef SHRINKING_GENERATOR_D66_TYPES_H
#define SHRINKING_GENERATOR_D66_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define SHRINKING_GENERATOR_KEY_BYTES_D66 8U
#define SHRINKING_GENERATOR_POLY_A_D66 0x1002DU
#define SHRINKING_GENERATOR_POLY_B_D66 0x20009U
typedef struct {
    uint16_t a;
    uint32_t b;
} shrinking_generator_d66_ctx_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} shrinking_generator_d66_meta_t;

#endif /* SHRINKING_GENERATOR_D66_TYPES_H */
