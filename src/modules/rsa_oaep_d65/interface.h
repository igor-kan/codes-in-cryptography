#ifndef RSA_OAEP_D65_INTERFACE_H
#define RSA_OAEP_D65_INTERFACE_H

#include "types.h"
#include "errors.h"

rsa_oaep_d65_err_t rsa_oaep_d65_init(rsa_oaep_d65_t* key, uint64_t p, uint64_t q, uint64_t e);
rsa_oaep_d65_err_t rsa_oaep_d65_encrypt(const rsa_oaep_d65_t* key, const uint8_t* msg, size_t mlen, const uint8_t seed[RSA_OAEP_HASH_BYTES_D65], uint8_t* out, size_t out_cap);
rsa_oaep_d65_err_t rsa_oaep_d65_decrypt(const rsa_oaep_d65_t* key, const uint8_t* in, size_t inlen, uint8_t* out, size_t out_cap, size_t* outlen);

rsa_oaep_d65_err_t rsa_oaep_d65_validate_len(size_t n);
uint64_t rsa_oaep_d65_fast_fold_u64(const uint64_t* xs, size_t n);
uint64_t rsa_oaep_d65_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb);
rsa_oaep_d65_err_t rsa_oaep_d65_verify_guard(bool cond);

#endif /* RSA_OAEP_D65_INTERFACE_H */
