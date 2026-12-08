#ifndef SHRINKING_GENERATOR_D66_INTERFACE_H
#define SHRINKING_GENERATOR_D66_INTERFACE_H

#include "types.h"
#include "errors.h"

void shrinking_generator_d66_init(shrinking_generator_d66_ctx_t* ctx, const uint8_t key[SHRINKING_GENERATOR_KEY_BYTES_D66]);
uint8_t shrinking_generator_d66_next_byte(shrinking_generator_d66_ctx_t* ctx);
void shrinking_generator_d66_crypt(const uint8_t key[SHRINKING_GENERATOR_KEY_BYTES_D66], const uint8_t* in, uint8_t* out, size_t len);

shrinking_generator_d66_err_t shrinking_generator_d66_validate_len(size_t n);
uint64_t shrinking_generator_d66_fast_fold_u64(const uint64_t* xs, size_t n);
uint64_t shrinking_generator_d66_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb);
shrinking_generator_d66_err_t shrinking_generator_d66_verify_guard(bool cond);

#endif /* SHRINKING_GENERATOR_D66_INTERFACE_H */
