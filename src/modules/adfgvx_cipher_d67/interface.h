#ifndef ADFGVX_CIPHER_D67_INTERFACE_H
#define ADFGVX_CIPHER_D67_INTERFACE_H

#include "types.h"
#include "errors.h"

adfgvx_cipher_d67_err_t adfgvx_cipher_d67_init(adfgvx_cipher_d67_t* cipher, const char* square_key, const char* trans_key);
adfgvx_cipher_d67_err_t adfgvx_cipher_d67_encrypt(const adfgvx_cipher_d67_t* cipher, const char* in, size_t len, char* out);
adfgvx_cipher_d67_err_t adfgvx_cipher_d67_decrypt(const adfgvx_cipher_d67_t* cipher, const char* in, size_t len, char* out);

adfgvx_cipher_d67_err_t adfgvx_cipher_d67_validate_len(size_t n);
uint64_t adfgvx_cipher_d67_fast_fold_u64(const uint64_t* xs, size_t n);
uint64_t adfgvx_cipher_d67_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb);
adfgvx_cipher_d67_err_t adfgvx_cipher_d67_verify_guard(bool cond);

#endif /* ADFGVX_CIPHER_D67_INTERFACE_H */
