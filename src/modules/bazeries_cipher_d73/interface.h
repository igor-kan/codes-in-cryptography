#ifndef BAZERIES_CIPHER_D73_INTERFACE_H
#define BAZERIES_CIPHER_D73_INTERFACE_H

#include "types.h"
#include "errors.h"

bazeries_cipher_d73_err_t bazeries_cipher_d73_init(bazeries_cipher_d73_t* cipher, const char* key, size_t klen, const char* num, size_t nlen);
bazeries_cipher_d73_err_t bazeries_cipher_d73_encrypt(const bazeries_cipher_d73_t* cipher, const char* in, size_t len, char* out);
bazeries_cipher_d73_err_t bazeries_cipher_d73_decrypt(const bazeries_cipher_d73_t* cipher, const char* in, size_t len, char* out);

bazeries_cipher_d73_err_t bazeries_cipher_d73_validate_len(size_t n);
uint64_t bazeries_cipher_d73_fast_fold_u64(const uint64_t* xs, size_t n);
uint64_t bazeries_cipher_d73_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb);
bazeries_cipher_d73_err_t bazeries_cipher_d73_verify_guard(bool cond);

#endif /* BAZERIES_CIPHER_D73_INTERFACE_H */
