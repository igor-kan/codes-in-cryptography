#ifndef MILLER_RABIN_D68_INTERFACE_H
#define MILLER_RABIN_D68_INTERFACE_H

#include "types.h"
#include "errors.h"

miller_rabin_d68_err_t miller_rabin_d68_init(miller_rabin_d68_ctx_t* ctx, uint32_t rounds);
miller_rabin_d68_err_t miller_rabin_d68_test(const miller_rabin_d68_ctx_t* ctx, uint64_t n, bool* is_prime);
miller_rabin_d68_err_t miller_rabin_d68_next_prime(const miller_rabin_d68_ctx_t* ctx, uint64_t start, uint64_t* found);

miller_rabin_d68_err_t miller_rabin_d68_validate_len(size_t n);
uint64_t miller_rabin_d68_fast_fold_u64(const uint64_t* xs, size_t n);
uint64_t miller_rabin_d68_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb);
miller_rabin_d68_err_t miller_rabin_d68_verify_guard(bool cond);

#endif /* MILLER_RABIN_D68_INTERFACE_H */
