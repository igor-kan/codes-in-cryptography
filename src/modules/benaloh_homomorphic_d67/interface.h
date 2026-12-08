#ifndef BENALOH_HOMOMORPHIC_D67_INTERFACE_H
#define BENALOH_HOMOMORPHIC_D67_INTERFACE_H

#include "types.h"
#include "errors.h"

benaloh_homomorphic_d67_err_t benaloh_homomorphic_d67_init(benaloh_homomorphic_d67_key_t* key, uint64_t p, uint64_t q, uint32_t r);
benaloh_homomorphic_d67_err_t benaloh_homomorphic_d67_encrypt(const benaloh_homomorphic_d67_key_t* key, uint32_t msg, uint64_t rnd, uint64_t* out);
benaloh_homomorphic_d67_err_t benaloh_homomorphic_d67_decrypt(const benaloh_homomorphic_d67_key_t* key, uint64_t cipher, uint32_t* msg);
benaloh_homomorphic_d67_err_t benaloh_homomorphic_d67_add(const benaloh_homomorphic_d67_key_t* key, uint64_t c1, uint64_t c2, uint64_t* out);

benaloh_homomorphic_d67_err_t benaloh_homomorphic_d67_validate_len(size_t n);
uint64_t benaloh_homomorphic_d67_fast_fold_u64(const uint64_t* xs, size_t n);
uint64_t benaloh_homomorphic_d67_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb);
benaloh_homomorphic_d67_err_t benaloh_homomorphic_d67_verify_guard(bool cond);

#endif /* BENALOH_HOMOMORPHIC_D67_INTERFACE_H */
