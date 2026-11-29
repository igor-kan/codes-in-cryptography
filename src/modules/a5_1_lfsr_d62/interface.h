#ifndef A5_1_LFSR_D62_INTERFACE_H
#define A5_1_LFSR_D62_INTERFACE_H

#include "types.h"
#include "errors.h"

void a5_1_init_d62(a5_1_state_d62_t* st, uint64_t key, uint32_t frame);
uint8_t a5_1_next_bit_d62(a5_1_state_d62_t* st);
void a5_1_keystream_d62(a5_1_state_d62_t* st, uint8_t* out, size_t nbytes);
void a5_1_encrypt_d62(uint64_t key, uint32_t frame, const uint8_t* in, uint8_t* out, size_t n);

a5_1_lfsr_d62_err_t a5_1_lfsr_d62_validate_len(size_t n);
uint64_t a5_1_lfsr_d62_fast_fold_u64(const uint64_t* xs, size_t n);
uint64_t a5_1_lfsr_d62_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb);
a5_1_lfsr_d62_err_t a5_1_lfsr_d62_verify_guard(bool cond);

#endif /* A5_1_LFSR_D62_INTERFACE_H */
