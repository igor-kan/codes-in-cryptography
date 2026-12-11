#ifndef FIBONACCI_LFSR_D69_TYPES_H
#define FIBONACCI_LFSR_D69_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define FIBONACCI_LFSR_D69_MAX_BYTES 256U
typedef struct {
    uint16_t state;
    uint16_t taps;
} fibonacci_lfsr_d69_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} fibonacci_lfsr_d69_meta_t;

#endif /* FIBONACCI_LFSR_D69_TYPES_H */
