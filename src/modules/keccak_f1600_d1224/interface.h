#ifndef KECCAK_F1600_D1224_INTERFACE_H
#define KECCAK_F1600_D1224_INTERFACE_H

#include "types.h"
#include "errors.h"

void keccak_f1600_d1224(uint64_t a[25]);

keccak_f1600_d1224_err_t keccak_f1600_d1224_validate_len(size_t n);
uint64_t keccak_f1600_d1224_fast_fold_u64(const uint64_t* xs, size_t n);
uint64_t keccak_f1600_d1224_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb);
keccak_f1600_d1224_err_t keccak_f1600_d1224_verify_guard(bool cond);

#endif /* KECCAK_F1600_D1224_INTERFACE_H */
