#ifndef MORBIT_CIPHER_D73_INTERFACE_H
#define MORBIT_CIPHER_D73_INTERFACE_H

#include "types.h"
#include "errors.h"

morbit_cipher_d73_err_t morbit_cipher_d73_init(morbit_cipher_d73_t* cipher, const char* key, size_t klen);
morbit_cipher_d73_err_t morbit_cipher_d73_encrypt(const morbit_cipher_d73_t* cipher, const char* in, size_t len, char* out, size_t* out_len);
morbit_cipher_d73_err_t morbit_cipher_d73_decrypt(const morbit_cipher_d73_t* cipher, const char* in, size_t len, char* out, size_t* out_len);

morbit_cipher_d73_err_t morbit_cipher_d73_validate_len(size_t n);
uint64_t morbit_cipher_d73_fast_fold_u64(const uint64_t* xs, size_t n);
uint64_t morbit_cipher_d73_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb);
morbit_cipher_d73_err_t morbit_cipher_d73_verify_guard(bool cond);

#endif /* MORBIT_CIPHER_D73_INTERFACE_H */
