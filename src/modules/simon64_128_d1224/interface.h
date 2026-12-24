#ifndef SIMON64_128_D1224_INTERFACE_H
#define SIMON64_128_D1224_INTERFACE_H

#include "types.h"
#include "errors.h"

void simon64_expand_d1224(const uint32_t k[4], uint32_t rk[44]);
void simon64_enc_d1224(uint32_t blk[2], const uint32_t rk[44]);
void simon64_dec_d1224(uint32_t blk[2], const uint32_t rk[44]);

simon64_128_d1224_err_t simon64_128_d1224_validate_len(size_t n);
uint64_t simon64_128_d1224_fast_fold_u64(const uint64_t* xs, size_t n);
uint64_t simon64_128_d1224_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb);
simon64_128_d1224_err_t simon64_128_d1224_verify_guard(bool cond);

#endif /* SIMON64_128_D1224_INTERFACE_H */
