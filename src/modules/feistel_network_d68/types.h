#ifndef FEISTEL_NETWORK_D68_TYPES_H
#define FEISTEL_NETWORK_D68_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define FEISTEL_NETWORK_D68_ROUNDS 8U
typedef struct {
    uint32_t rounds;
    uint32_t key[FEISTEL_NETWORK_D68_ROUNDS];
} feistel_network_d68_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} feistel_network_d68_meta_t;

#endif /* FEISTEL_NETWORK_D68_TYPES_H */
