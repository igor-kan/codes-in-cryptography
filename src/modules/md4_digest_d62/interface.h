#ifndef MD4_DIGEST_D62_INTERFACE_H
#define MD4_DIGEST_D62_INTERFACE_H

#include "types.h"
#include "errors.h"

void md4_init_d62(md4_ctx_d62_t* ctx);
void md4_update_d62(md4_ctx_d62_t* ctx, const uint8_t* data, size_t len);
void md4_final_d62(md4_ctx_d62_t* ctx, uint8_t out[16]);
void md4_digest_d62(const uint8_t* data, size_t len, uint8_t out[16]);

md4_digest_d62_err_t md4_digest_d62_validate_len(size_t n);
uint64_t md4_digest_d62_fast_fold_u64(const uint64_t* xs, size_t n);
uint64_t md4_digest_d62_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb);
md4_digest_d62_err_t md4_digest_d62_verify_guard(bool cond);

#endif /* MD4_DIGEST_D62_INTERFACE_H */
