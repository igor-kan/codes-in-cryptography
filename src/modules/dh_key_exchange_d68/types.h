#ifndef DH_KEY_EXCHANGE_D68_TYPES_H
#define DH_KEY_EXCHANGE_D68_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct {
    uint64_t p;
    uint64_t g;
} dh_key_exchange_d68_params_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} dh_key_exchange_d68_meta_t;

#endif /* DH_KEY_EXCHANGE_D68_TYPES_H */
