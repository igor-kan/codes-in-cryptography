#ifndef ASCON_PERM_D1223_INTERFACE_H
#define ASCON_PERM_D1223_INTERFACE_H

#include "types.h"
#include "errors.h"

void ascon_p12_d1223(uint64_t s[5]);

ascon_perm_d1223_err_t ascon_perm_d1223_validate_len(size_t n);
uint64_t ascon_perm_d1223_fast_fold_u64(const uint64_t* xs, size_t n);
uint64_t ascon_perm_d1223_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb);
ascon_perm_d1223_err_t ascon_perm_d1223_verify_guard(bool cond);

#endif /* ASCON_PERM_D1223_INTERFACE_H */
