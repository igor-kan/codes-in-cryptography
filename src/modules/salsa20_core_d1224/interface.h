#ifndef SALSA20_CORE_D1224_INTERFACE_H
#define SALSA20_CORE_D1224_INTERFACE_H

#include "types.h"
#include "errors.h"

void salsa20_core_d1224(const uint32_t in[16], uint32_t out[16]);

salsa20_core_d1224_err_t salsa20_core_d1224_validate_len(size_t n);
uint64_t salsa20_core_d1224_fast_fold_u64(const uint64_t* xs, size_t n);
uint64_t salsa20_core_d1224_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb);
salsa20_core_d1224_err_t salsa20_core_d1224_verify_guard(bool cond);

#endif /* SALSA20_CORE_D1224_INTERFACE_H */
