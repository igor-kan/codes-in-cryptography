#ifndef ISAAC_CSPRNG_D63_INTERFACE_H
#define ISAAC_CSPRNG_D63_INTERFACE_H

#include "types.h"
#include "errors.h"

void isaac_seed_d63(isaac_state_d63_t* st, uint64_t seed);
uint32_t isaac_next_u32_d63(isaac_state_d63_t* st);
uint64_t isaac_next_u64_d63(isaac_state_d63_t* st);
bool isaac_bytes_d63(isaac_state_d63_t* st, uint8_t* out, size_t len);

isaac_csprng_d63_err_t isaac_csprng_d63_validate_len(size_t n);
uint64_t isaac_csprng_d63_fast_fold_u64(const uint64_t* xs, size_t n);
uint64_t isaac_csprng_d63_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb);
isaac_csprng_d63_err_t isaac_csprng_d63_verify_guard(bool cond);

#endif /* ISAAC_CSPRNG_D63_INTERFACE_H */
