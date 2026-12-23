#ifndef RSA_CRT_MODEXP_D1223_TYPES_H
#define RSA_CRT_MODEXP_D1223_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct {
    uint64_t p;
    uint64_t q;
    uint64_t qinv;
} crt_key_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} rsa_crt_modexp_d1223_meta_t;

#endif /* RSA_CRT_MODEXP_D1223_TYPES_H */
