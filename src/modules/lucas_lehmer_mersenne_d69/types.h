#ifndef LUCAS_LEHMER_MERSENNE_D69_TYPES_H
#define LUCAS_LEHMER_MERSENNE_D69_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define LUCAS_LEHMER_MERSENNE_D69_MAX_P 63U
typedef struct {
    uint32_t p;
    uint64_t mersenne;
} lucas_lehmer_mersenne_d69_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} lucas_lehmer_mersenne_d69_meta_t;

#endif /* LUCAS_LEHMER_MERSENNE_D69_TYPES_H */
