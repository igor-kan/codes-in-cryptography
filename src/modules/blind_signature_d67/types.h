#ifndef BLIND_SIGNATURE_D67_TYPES_H
#define BLIND_SIGNATURE_D67_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct {
    uint64_t n;
    uint64_t e;
    uint64_t d;
    uint64_t phi;
} blind_signature_d67_key_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} blind_signature_d67_meta_t;

#endif /* BLIND_SIGNATURE_D67_TYPES_H */
