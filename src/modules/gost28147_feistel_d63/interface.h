#ifndef GOST28147_FEISTEL_D63_INTERFACE_H
#define GOST28147_FEISTEL_D63_INTERFACE_H

#include "types.h"
#include "errors.h"

void gost28147_set_key_d63(gost28147_key_d63_t* k, const uint8_t key[32]);
void gost28147_encrypt_block_d63(const gost28147_key_d63_t* k, const uint8_t in[8], uint8_t out[8]);
void gost28147_decrypt_block_d63(const gost28147_key_d63_t* k, const uint8_t in[8], uint8_t out[8]);
void gost28147_ctr_crypt_d63(const gost28147_key_d63_t* k, uint64_t nonce, const uint8_t* in, uint8_t* out, size_t len);

gost28147_feistel_d63_err_t gost28147_feistel_d63_validate_len(size_t n);
uint64_t gost28147_feistel_d63_fast_fold_u64(const uint64_t* xs, size_t n);
uint64_t gost28147_feistel_d63_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb);
gost28147_feistel_d63_err_t gost28147_feistel_d63_verify_guard(bool cond);

#endif /* GOST28147_FEISTEL_D63_INTERFACE_H */
