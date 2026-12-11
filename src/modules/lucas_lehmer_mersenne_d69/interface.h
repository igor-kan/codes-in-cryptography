#ifndef LUCAS_LEHMER_MERSENNE_D69_INTERFACE_H
#define LUCAS_LEHMER_MERSENNE_D69_INTERFACE_H

#include "types.h"
#include "errors.h"

lucas_lehmer_mersenne_d69_err_t lucas_lehmer_mersenne_d69_init(lucas_lehmer_mersenne_d69_t* ctx, uint32_t p);
lucas_lehmer_mersenne_d69_err_t lucas_lehmer_mersenne_d69_test(const lucas_lehmer_mersenne_d69_t* ctx, bool* is_prime);
uint64_t lucas_lehmer_mersenne_d69_value(const lucas_lehmer_mersenne_d69_t* ctx);

lucas_lehmer_mersenne_d69_err_t lucas_lehmer_mersenne_d69_validate_len(size_t n);
uint64_t lucas_lehmer_mersenne_d69_fast_fold_u64(const uint64_t* xs, size_t n);
uint64_t lucas_lehmer_mersenne_d69_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb);
lucas_lehmer_mersenne_d69_err_t lucas_lehmer_mersenne_d69_verify_guard(bool cond);

#endif /* LUCAS_LEHMER_MERSENNE_D69_INTERFACE_H */
