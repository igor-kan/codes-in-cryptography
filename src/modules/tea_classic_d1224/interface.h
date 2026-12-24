#ifndef TEA_CLASSIC_D1224_INTERFACE_H
#define TEA_CLASSIC_D1224_INTERFACE_H

#include "types.h"
#include "errors.h"

void tea_enc_d1224(uint32_t v[2], const uint32_t k[4]);
void tea_dec_d1224(uint32_t v[2], const uint32_t k[4]);

tea_classic_d1224_err_t tea_classic_d1224_validate_len(size_t n);
uint64_t tea_classic_d1224_fast_fold_u64(const uint64_t* xs, size_t n);
uint64_t tea_classic_d1224_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb);
tea_classic_d1224_err_t tea_classic_d1224_verify_guard(bool cond);

#endif /* TEA_CLASSIC_D1224_INTERFACE_H */
