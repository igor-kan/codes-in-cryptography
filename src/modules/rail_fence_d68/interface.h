#ifndef RAIL_FENCE_D68_INTERFACE_H
#define RAIL_FENCE_D68_INTERFACE_H

#include "types.h"
#include "errors.h"

rail_fence_d68_err_t rail_fence_d68_init(rail_fence_d68_t* cipher, size_t rails);
rail_fence_d68_err_t rail_fence_d68_encrypt(const rail_fence_d68_t* cipher, const char* in, size_t len, char* out);
rail_fence_d68_err_t rail_fence_d68_decrypt(const rail_fence_d68_t* cipher, const char* in, size_t len, char* out);

rail_fence_d68_err_t rail_fence_d68_validate_len(size_t n);
uint64_t rail_fence_d68_fast_fold_u64(const uint64_t* xs, size_t n);
uint64_t rail_fence_d68_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb);
rail_fence_d68_err_t rail_fence_d68_verify_guard(bool cond);

#endif /* RAIL_FENCE_D68_INTERFACE_H */
