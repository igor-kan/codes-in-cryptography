#ifndef AUTOKEY_CIPHER_D71_INTERFACE_H
#define AUTOKEY_CIPHER_D71_INTERFACE_H

#include "types.h"
#include "errors.h"

autokey_cipher_d71_err_t autokey_cipher_d71_init(autokey_cipher_d71_t* cipher, const char* key, size_t klen);
autokey_cipher_d71_err_t autokey_cipher_d71_encrypt(const autokey_cipher_d71_t* cipher, const char* in, size_t len, char* out);
autokey_cipher_d71_err_t autokey_cipher_d71_decrypt(const autokey_cipher_d71_t* cipher, const char* in, size_t len, char* out);

autokey_cipher_d71_err_t autokey_cipher_d71_validate_len(size_t n);
uint64_t autokey_cipher_d71_fast_fold_u64(const uint64_t* xs, size_t n);
uint64_t autokey_cipher_d71_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb);
autokey_cipher_d71_err_t autokey_cipher_d71_verify_guard(bool cond);

#endif /* AUTOKEY_CIPHER_D71_INTERFACE_H */
