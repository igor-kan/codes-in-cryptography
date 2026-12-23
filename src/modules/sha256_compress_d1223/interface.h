#ifndef SHA256_COMPRESS_D1223_INTERFACE_H
#define SHA256_COMPRESS_D1223_INTERFACE_H

#include "types.h"
#include "errors.h"

void sha256_digest_d1223(const uint8_t* data, size_t len, uint8_t out[32]);

sha256_compress_d1223_err_t sha256_compress_d1223_validate_len(size_t n);
uint64_t sha256_compress_d1223_fast_fold_u64(const uint64_t* xs, size_t n);
uint64_t sha256_compress_d1223_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb);
sha256_compress_d1223_err_t sha256_compress_d1223_verify_guard(bool cond);

#endif /* SHA256_COMPRESS_D1223_INTERFACE_H */
