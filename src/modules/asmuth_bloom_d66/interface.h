#ifndef ASMUTH_BLOOM_D66_INTERFACE_H
#define ASMUTH_BLOOM_D66_INTERFACE_H

#include "types.h"
#include "errors.h"

void asmuth_bloom_d66_init(asmuth_bloom_d66_params_t* params);
asmuth_bloom_d66_err_t asmuth_bloom_d66_split(const asmuth_bloom_d66_params_t* params, uint32_t secret, uint64_t seed, asmuth_bloom_d66_shares_t* shares);
asmuth_bloom_d66_err_t asmuth_bloom_d66_reconstruct(const asmuth_bloom_d66_params_t* params, const uint32_t* indices, const uint32_t* values, size_t count, uint32_t* secret_out);

asmuth_bloom_d66_err_t asmuth_bloom_d66_validate_len(size_t n);
uint64_t asmuth_bloom_d66_fast_fold_u64(const uint64_t* xs, size_t n);
uint64_t asmuth_bloom_d66_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb);
asmuth_bloom_d66_err_t asmuth_bloom_d66_verify_guard(bool cond);

#endif /* ASMUTH_BLOOM_D66_INTERFACE_H */
