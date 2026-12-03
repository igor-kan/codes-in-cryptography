#ifndef RSA_OAEP_D65_TYPES_H
#define RSA_OAEP_D65_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define RSA_OAEP_HASH_BYTES_D65 2U
typedef struct {
    uint64_t n;
    uint64_t e;
    uint64_t d;
    size_t k;
} rsa_oaep_d65_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} rsa_oaep_d65_meta_t;

#endif /* RSA_OAEP_D65_TYPES_H */
