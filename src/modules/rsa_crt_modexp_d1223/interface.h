#ifndef RSA_CRT_MODEXP_D1223_INTERFACE_H
#define RSA_CRT_MODEXP_D1223_INTERFACE_H

#include "types.h"
#include "errors.h"

uint64_t mod_pow_g_d1223(uint64_t b, uint64_t e, uint64_t mod);
uint64_t crt_pow_d1223(uint64_t m, uint64_t d, uint64_t p, uint64_t q, uint64_t qinv);

rsa_crt_modexp_d1223_err_t rsa_crt_modexp_d1223_validate_len(size_t n);
uint64_t rsa_crt_modexp_d1223_fast_fold_u64(const uint64_t* xs, size_t n);
uint64_t rsa_crt_modexp_d1223_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb);
rsa_crt_modexp_d1223_err_t rsa_crt_modexp_d1223_verify_guard(bool cond);

#endif /* RSA_CRT_MODEXP_D1223_INTERFACE_H */
