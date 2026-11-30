#ifndef LAMPORT_OTS_SHA256_D63_INTERFACE_H
#define LAMPORT_OTS_SHA256_D63_INTERFACE_H

#include "types.h"
#include "errors.h"

void sha256_d63(const uint8_t* data, size_t len, uint8_t out[32]);
void lamport_keygen_d63(lamport_sk_d63_t* sk, lamport_pk_d63_t* pk, uint64_t seed);
void lamport_sign_d63(const lamport_sk_d63_t* sk, const uint8_t* msg, size_t len, lamport_sig_d63_t* sig);
bool lamport_verify_d63(const lamport_pk_d63_t* pk, const uint8_t* msg, size_t len, const lamport_sig_d63_t* sig);

lamport_ots_sha256_d63_err_t lamport_ots_sha256_d63_validate_len(size_t n);
uint64_t lamport_ots_sha256_d63_fast_fold_u64(const uint64_t* xs, size_t n);
uint64_t lamport_ots_sha256_d63_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb);
lamport_ots_sha256_d63_err_t lamport_ots_sha256_d63_verify_guard(bool cond);

#endif /* LAMPORT_OTS_SHA256_D63_INTERFACE_H */
