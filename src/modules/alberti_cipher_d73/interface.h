#ifndef ALBERTI_CIPHER_D73_INTERFACE_H
#define ALBERTI_CIPHER_D73_INTERFACE_H

#include "types.h"
#include "errors.h"

alberti_cipher_d73_err_t alberti_cipher_d73_init(alberti_cipher_d73_t* cipher, const char* key, size_t klen, size_t period);
alberti_cipher_d73_err_t alberti_cipher_d73_encrypt(const alberti_cipher_d73_t* cipher, const char* in, size_t len, char* out);
alberti_cipher_d73_err_t alberti_cipher_d73_decrypt(const alberti_cipher_d73_t* cipher, const char* in, size_t len, char* out);

alberti_cipher_d73_err_t alberti_cipher_d73_validate_len(size_t n);
uint64_t alberti_cipher_d73_fast_fold_u64(const uint64_t* xs, size_t n);
uint64_t alberti_cipher_d73_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb);
alberti_cipher_d73_err_t alberti_cipher_d73_verify_guard(bool cond);

#endif /* ALBERTI_CIPHER_D73_INTERFACE_H */
