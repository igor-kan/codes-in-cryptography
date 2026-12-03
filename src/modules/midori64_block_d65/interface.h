#ifndef MIDORI64_BLOCK_D65_INTERFACE_H
#define MIDORI64_BLOCK_D65_INTERFACE_H

#include "types.h"
#include "errors.h"

void midori64_set_key_d65(midori64_key_d65_t* key, const uint8_t master[MIDORI_KEY_BYTES_D65]);
void midori64_encrypt_block_d65(const midori64_key_d65_t* key, const uint8_t in[8], uint8_t out[8]);
void midori64_decrypt_block_d65(const midori64_key_d65_t* key, const uint8_t in[8], uint8_t out[8]);

midori64_block_d65_err_t midori64_block_d65_validate_len(size_t n);
uint64_t midori64_block_d65_fast_fold_u64(const uint64_t* xs, size_t n);
uint64_t midori64_block_d65_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb);
midori64_block_d65_err_t midori64_block_d65_verify_guard(bool cond);

#endif /* MIDORI64_BLOCK_D65_INTERFACE_H */
