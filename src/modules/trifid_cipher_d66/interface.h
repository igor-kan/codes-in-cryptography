#ifndef TRIFID_CIPHER_D66_INTERFACE_H
#define TRIFID_CIPHER_D66_INTERFACE_H

#include "types.h"
#include "errors.h"

trifid_cipher_d66_err_t trifid_cipher_d66_init(trifid_cipher_d66_t* cipher, const char* keyword, size_t period);
trifid_cipher_d66_err_t trifid_cipher_d66_encrypt(const trifid_cipher_d66_t* cipher, const char* in, size_t len, char* out);
trifid_cipher_d66_err_t trifid_cipher_d66_decrypt(const trifid_cipher_d66_t* cipher, const char* in, size_t len, char* out);

trifid_cipher_d66_err_t trifid_cipher_d66_validate_len(size_t n);
uint64_t trifid_cipher_d66_fast_fold_u64(const uint64_t* xs, size_t n);
uint64_t trifid_cipher_d66_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb);
trifid_cipher_d66_err_t trifid_cipher_d66_verify_guard(bool cond);

#endif /* TRIFID_CIPHER_D66_INTERFACE_H */
