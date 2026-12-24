#ifndef DIFFIE_HELLMAN_D1224_TYPES_H
#define DIFFIE_HELLMAN_D1224_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define DH_P 4294967087ULL
#define DH_G 4ULL
typedef struct {
    uint64_t priv;
    uint64_t pub;
} dh_pair_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} diffie_hellman_d1224_meta_t;

#endif /* DIFFIE_HELLMAN_D1224_TYPES_H */
