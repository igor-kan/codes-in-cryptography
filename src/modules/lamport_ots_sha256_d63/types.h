#ifndef LAMPORT_OTS_SHA256_D63_TYPES_H
#define LAMPORT_OTS_SHA256_D63_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define LAMPORT_BITS_D63 256U
#define LAMPORT_COMPONENTS_D63 512U
typedef struct {
    uint32_t h[8];
    uint64_t total;
    uint8_t buf[64];
} sha256_ctx_d63_t;

typedef struct {
    uint8_t sk[LAMPORT_COMPONENTS_D63][32];
} lamport_sk_d63_t;

typedef struct {
    uint8_t pk[LAMPORT_COMPONENTS_D63][32];
} lamport_pk_d63_t;

typedef struct {
    uint8_t sig[LAMPORT_COMPONENTS_D63][32];
} lamport_sig_d63_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} lamport_ots_sha256_d63_meta_t;

#endif /* LAMPORT_OTS_SHA256_D63_TYPES_H */
