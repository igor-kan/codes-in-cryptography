#ifndef SM3_HASH_D65_INTERFACE_H
#define SM3_HASH_D65_INTERFACE_H

#include "types.h"
#include "errors.h"

void sm3_init_d65(sm3_ctx_d65_t* ctx);
void sm3_update_d65(sm3_ctx_d65_t* ctx, const uint8_t* data, size_t len);
void sm3_final_d65(sm3_ctx_d65_t* ctx, uint8_t out[SM3_DIGEST_D65]);
void sm3_hash_d65(const uint8_t* data, size_t len, uint8_t out[SM3_DIGEST_D65]);

sm3_hash_d65_err_t sm3_hash_d65_validate_len(size_t n);
uint64_t sm3_hash_d65_fast_fold_u64(const uint64_t* xs, size_t n);
uint64_t sm3_hash_d65_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb);
sm3_hash_d65_err_t sm3_hash_d65_verify_guard(bool cond);

#endif /* SM3_HASH_D65_INTERFACE_H */
