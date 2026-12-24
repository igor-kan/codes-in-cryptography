#ifndef BLAKE2S_ROUND_D1224_INTERFACE_H
#define BLAKE2S_ROUND_D1224_INTERFACE_H

#include "types.h"
#include "errors.h"

void blake2s_256_d1224(const uint8_t* msg, size_t len, uint8_t out[32]);

blake2s_round_d1224_err_t blake2s_round_d1224_validate_len(size_t n);
uint64_t blake2s_round_d1224_fast_fold_u64(const uint64_t* xs, size_t n);
uint64_t blake2s_round_d1224_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb);
blake2s_round_d1224_err_t blake2s_round_d1224_verify_guard(bool cond);

#endif /* BLAKE2S_ROUND_D1224_INTERFACE_H */
