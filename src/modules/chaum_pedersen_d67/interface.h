#ifndef CHAUM_PEDERSEN_D67_INTERFACE_H
#define CHAUM_PEDERSEN_D67_INTERFACE_H

#include "types.h"
#include "errors.h"

chaum_pedersen_d67_err_t chaum_pedersen_d67_init(chaum_pedersen_d67_key_t* key, uint64_t p, uint64_t g, uint64_t t, uint64_t w);
chaum_pedersen_d67_err_t chaum_pedersen_d67_prove(const chaum_pedersen_d67_key_t* key, uint64_t r, uint64_t c, uint64_t* a, uint64_t* b, uint64_t* s);
chaum_pedersen_d67_err_t chaum_pedersen_d67_verify(const chaum_pedersen_d67_key_t* key, uint64_t a, uint64_t b, uint64_t c, uint64_t s, bool* ok);

chaum_pedersen_d67_err_t chaum_pedersen_d67_validate_len(size_t n);
uint64_t chaum_pedersen_d67_fast_fold_u64(const uint64_t* xs, size_t n);
uint64_t chaum_pedersen_d67_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb);
chaum_pedersen_d67_err_t chaum_pedersen_d67_verify_guard(bool cond);

#endif /* CHAUM_PEDERSEN_D67_INTERFACE_H */
