#ifndef SM4_BLOCK_D65_INTERFACE_H
#define SM4_BLOCK_D65_INTERFACE_H

#include "types.h"
#include "errors.h"

void sm4_set_key_d65(sm4_key_d65_t* key, const uint8_t master[SM4_KEY_BYTES_D65]);
void sm4_encrypt_block_d65(const sm4_key_d65_t* key, const uint8_t in[SM4_BLOCK_BYTES_D65], uint8_t out[SM4_BLOCK_BYTES_D65]);
void sm4_decrypt_block_d65(const sm4_key_d65_t* key, const uint8_t in[SM4_BLOCK_BYTES_D65], uint8_t out[SM4_BLOCK_BYTES_D65]);
void sm4_ctr_crypt_d65(const sm4_key_d65_t* key, const uint8_t nonce[8], const uint8_t* in, uint8_t* out, size_t len);

sm4_block_d65_err_t sm4_block_d65_validate_len(size_t n);
uint64_t sm4_block_d65_fast_fold_u64(const uint64_t* xs, size_t n);
uint64_t sm4_block_d65_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb);
sm4_block_d65_err_t sm4_block_d65_verify_guard(bool cond);

#endif /* SM4_BLOCK_D65_INTERFACE_H */
