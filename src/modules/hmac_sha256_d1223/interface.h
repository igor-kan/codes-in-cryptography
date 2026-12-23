#ifndef HMAC_SHA256_D1223_INTERFACE_H
#define HMAC_SHA256_D1223_INTERFACE_H

#include "types.h"
#include "errors.h"

void hmac_sha256_d1223(const uint8_t* key, size_t klen, const uint8_t* msg, size_t mlen, uint8_t out[32]);

hmac_sha256_d1223_err_t hmac_sha256_d1223_validate_len(size_t n);
uint64_t hmac_sha256_d1223_fast_fold_u64(const uint64_t* xs, size_t n);
uint64_t hmac_sha256_d1223_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb);
hmac_sha256_d1223_err_t hmac_sha256_d1223_verify_guard(bool cond);

#endif /* HMAC_SHA256_D1223_INTERFACE_H */
