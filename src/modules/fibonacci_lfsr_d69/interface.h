#ifndef FIBONACCI_LFSR_D69_INTERFACE_H
#define FIBONACCI_LFSR_D69_INTERFACE_H

#include "types.h"
#include "errors.h"

fibonacci_lfsr_d69_err_t fibonacci_lfsr_d69_init(fibonacci_lfsr_d69_t* ctx, uint16_t seed, uint16_t taps);
fibonacci_lfsr_d69_err_t fibonacci_lfsr_d69_stream(const fibonacci_lfsr_d69_t* ctx, size_t len, uint8_t* out);
fibonacci_lfsr_d69_err_t fibonacci_lfsr_d69_crypt(fibonacci_lfsr_d69_t* ctx, const uint8_t* in, size_t len, uint8_t* out);

fibonacci_lfsr_d69_err_t fibonacci_lfsr_d69_validate_len(size_t n);
uint64_t fibonacci_lfsr_d69_fast_fold_u64(const uint64_t* xs, size_t n);
uint64_t fibonacci_lfsr_d69_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb);
fibonacci_lfsr_d69_err_t fibonacci_lfsr_d69_verify_guard(bool cond);

#endif /* FIBONACCI_LFSR_D69_INTERFACE_H */
