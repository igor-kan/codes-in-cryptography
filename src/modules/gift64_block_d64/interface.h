#ifndef GIFT64_BLOCK_D64_INTERFACE_H
#define GIFT64_BLOCK_D64_INTERFACE_H

#include "types.h"
#include "errors.h"

void gift64_set_key_d64(gift64_key_d64_t* key, const uint8_t master[8]);
void gift64_encrypt_block_d64(const gift64_key_d64_t* key, const uint8_t in[8], uint8_t out[8]);
void gift64_decrypt_block_d64(const gift64_key_d64_t* key, const uint8_t in[8], uint8_t out[8]);
void gift64_ctr_crypt_d64(const gift64_key_d64_t* key, uint64_t nonce, const uint8_t* in, uint8_t* out, size_t len);

gift64_block_d64_err_t gift64_block_d64_validate_len(size_t n);
uint64_t gift64_block_d64_fast_fold_u64(const uint64_t* xs, size_t n);
uint64_t gift64_block_d64_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb);
gift64_block_d64_err_t gift64_block_d64_verify_guard(bool cond);

#endif /* GIFT64_BLOCK_D64_INTERFACE_H */
