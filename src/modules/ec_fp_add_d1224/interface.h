#ifndef EC_FP_ADD_D1224_INTERFACE_H
#define EC_FP_ADD_D1224_INTERFACE_H

#include "types.h"
#include "errors.h"

ec_pt_t ec_add_d1224(ec_pt_t p, ec_pt_t q, uint64_t a, uint64_t mod);
ec_pt_t ec_mul_d1224(ec_pt_t p, uint64_t k, uint64_t a, uint64_t mod);

ec_fp_add_d1224_err_t ec_fp_add_d1224_validate_len(size_t n);
uint64_t ec_fp_add_d1224_fast_fold_u64(const uint64_t* xs, size_t n);
uint64_t ec_fp_add_d1224_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb);
ec_fp_add_d1224_err_t ec_fp_add_d1224_verify_guard(bool cond);

#endif /* EC_FP_ADD_D1224_INTERFACE_H */
