#ifndef SIMECK64_BLOCK_D64_INTERFACE_H
#define SIMECK64_BLOCK_D64_INTERFACE_H

#include "types.h"
#include "errors.h"

void simeck64_set_key_d64(simeck64_key_d64_t* key, const uint8_t master[16]);
void simeck64_encrypt_block_d64(const simeck64_key_d64_t* key, const uint8_t in[8], uint8_t out[8]);
void simeck64_decrypt_block_d64(const simeck64_key_d64_t* key, const uint8_t in[8], uint8_t out[8]);
void simeck64_ctr_crypt_d64(const simeck64_key_d64_t* key, uint64_t nonce, const uint8_t* in, uint8_t* out, size_t len);

simeck64_block_d64_err_t simeck64_block_d64_validate_len(size_t n);
uint64_t simeck64_block_d64_fast_fold_u64(const uint64_t* xs, size_t n);
uint64_t simeck64_block_d64_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb);
simeck64_block_d64_err_t simeck64_block_d64_verify_guard(bool cond);

#endif /* SIMECK64_BLOCK_D64_INTERFACE_H */
