#ifndef SHAMIR_GF257_D1223_INTERFACE_H
#define SHAMIR_GF257_D1223_INTERFACE_H

#include "types.h"
#include "errors.h"

int sss_eval_d1223(const int* coeffs, int t, int x);
int sss_recover_d1223(const sss_share_t* shares, int t);

shamir_gf257_d1223_err_t shamir_gf257_d1223_validate_len(size_t n);
uint64_t shamir_gf257_d1223_fast_fold_u64(const uint64_t* xs, size_t n);
uint64_t shamir_gf257_d1223_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb);
shamir_gf257_d1223_err_t shamir_gf257_d1223_verify_guard(bool cond);

#endif /* SHAMIR_GF257_D1223_INTERFACE_H */
