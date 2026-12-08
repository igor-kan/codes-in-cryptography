#ifndef IDEA_BLOCK_D66_INTERFACE_H
#define IDEA_BLOCK_D66_INTERFACE_H

#include "types.h"
#include "errors.h"

void idea_block_d66_set_key(idea_block_d66_key_t* key, const uint8_t master[IDEA_KEY_BYTES_D66]);
void idea_block_d66_encrypt_block(const idea_block_d66_key_t* key, const uint8_t in[IDEA_BLOCK_BYTES_D66], uint8_t out[IDEA_BLOCK_BYTES_D66]);
void idea_block_d66_decrypt_block(const idea_block_d66_key_t* key, const uint8_t in[IDEA_BLOCK_BYTES_D66], uint8_t out[IDEA_BLOCK_BYTES_D66]);

idea_block_d66_err_t idea_block_d66_validate_len(size_t n);
uint64_t idea_block_d66_fast_fold_u64(const uint64_t* xs, size_t n);
uint64_t idea_block_d66_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb);
idea_block_d66_err_t idea_block_d66_verify_guard(bool cond);

#endif /* IDEA_BLOCK_D66_INTERFACE_H */
