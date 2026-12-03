#ifndef RECTANGLE_BLOCK_D65_INTERFACE_H
#define RECTANGLE_BLOCK_D65_INTERFACE_H

#include "types.h"
#include "errors.h"

void rectangle_set_key_d65(rectangle_key_d65_t* key, const uint8_t master[RECTANGLE_KEY_BYTES_D65]);
void rectangle_encrypt_block_d65(const rectangle_key_d65_t* key, const uint8_t in[RECTANGLE_BLOCK_BYTES_D65], uint8_t out[RECTANGLE_BLOCK_BYTES_D65]);
void rectangle_decrypt_block_d65(const rectangle_key_d65_t* key, const uint8_t in[RECTANGLE_BLOCK_BYTES_D65], uint8_t out[RECTANGLE_BLOCK_BYTES_D65]);

rectangle_block_d65_err_t rectangle_block_d65_validate_len(size_t n);
uint64_t rectangle_block_d65_fast_fold_u64(const uint64_t* xs, size_t n);
uint64_t rectangle_block_d65_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb);
rectangle_block_d65_err_t rectangle_block_d65_verify_guard(bool cond);

#endif /* RECTANGLE_BLOCK_D65_INTERFACE_H */
