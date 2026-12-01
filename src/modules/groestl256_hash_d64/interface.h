#ifndef GROESTL256_HASH_D64_INTERFACE_H
#define GROESTL256_HASH_D64_INTERFACE_H

#include "types.h"
#include "errors.h"

void groestl256_init_d64(groestl256_ctx_d64_t* ctx);
void groestl256_update_d64(groestl256_ctx_d64_t* ctx, const uint8_t* data, size_t len);
void groestl256_final_d64(groestl256_ctx_d64_t* ctx, uint8_t out[GROESTL_DIGEST_D64]);
void groestl256_hash_d64(const uint8_t* data, size_t len, uint8_t out[GROESTL_DIGEST_D64]);

groestl256_hash_d64_err_t groestl256_hash_d64_validate_len(size_t n);
uint64_t groestl256_hash_d64_fast_fold_u64(const uint64_t* xs, size_t n);
uint64_t groestl256_hash_d64_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb);
groestl256_hash_d64_err_t groestl256_hash_d64_verify_guard(bool cond);

#endif /* GROESTL256_HASH_D64_INTERFACE_H */
