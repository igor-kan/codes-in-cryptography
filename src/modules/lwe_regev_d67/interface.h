#ifndef LWE_REGEV_D67_INTERFACE_H
#define LWE_REGEV_D67_INTERFACE_H

#include "types.h"
#include "errors.h"

lwe_regev_d67_err_t lwe_regev_d67_init(lwe_regev_d67_key_t* key, uint32_t q, uint64_t seed);
lwe_regev_d67_err_t lwe_regev_d67_encrypt(const lwe_regev_d67_key_t* key, uint8_t bit, uint64_t rand_seed, uint32_t* out);
lwe_regev_d67_err_t lwe_regev_d67_decrypt(const lwe_regev_d67_key_t* key, const uint32_t* in, uint8_t* bit);

lwe_regev_d67_err_t lwe_regev_d67_validate_len(size_t n);
uint64_t lwe_regev_d67_fast_fold_u64(const uint64_t* xs, size_t n);
uint64_t lwe_regev_d67_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb);
lwe_regev_d67_err_t lwe_regev_d67_verify_guard(bool cond);

#endif /* LWE_REGEV_D67_INTERFACE_H */
