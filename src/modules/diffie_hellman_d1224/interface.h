#ifndef DIFFIE_HELLMAN_D1224_INTERFACE_H
#define DIFFIE_HELLMAN_D1224_INTERFACE_H

#include "types.h"
#include "errors.h"

uint64_t dh_pow_d1224(uint64_t base, uint64_t exp);
dh_pair_t dh_keygen_d1224(uint64_t priv);
uint64_t dh_shared_d1224(uint64_t peer_pub, uint64_t priv);

diffie_hellman_d1224_err_t diffie_hellman_d1224_validate_len(size_t n);
uint64_t diffie_hellman_d1224_fast_fold_u64(const uint64_t* xs, size_t n);
uint64_t diffie_hellman_d1224_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb);
diffie_hellman_d1224_err_t diffie_hellman_d1224_verify_guard(bool cond);

#endif /* DIFFIE_HELLMAN_D1224_INTERFACE_H */
