#ifndef BBS_MODULAR_PRNG_D62_INTERFACE_H
#define BBS_MODULAR_PRNG_D62_INTERFACE_H

#include "types.h"
#include "errors.h"

bool bbs_init_d62(bbs_state_d62_t* st, uint64_t p, uint64_t q, uint64_t seed);
uint32_t bbs_next_bit_d62(bbs_state_d62_t* st);
uint32_t bbs_next_bits_d62(bbs_state_d62_t* st, unsigned count);
uint64_t bbs_next_u64_d62(bbs_state_d62_t* st);

bbs_modular_prng_d62_err_t bbs_modular_prng_d62_validate_len(size_t n);
uint64_t bbs_modular_prng_d62_fast_fold_u64(const uint64_t* xs, size_t n);
uint64_t bbs_modular_prng_d62_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb);
bbs_modular_prng_d62_err_t bbs_modular_prng_d62_verify_guard(bool cond);

#endif /* BBS_MODULAR_PRNG_D62_INTERFACE_H */
