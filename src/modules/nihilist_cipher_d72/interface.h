#ifndef NIHILIST_CIPHER_D72_INTERFACE_H
#define NIHILIST_CIPHER_D72_INTERFACE_H

#include "types.h"
#include "errors.h"

nihilist_cipher_d72_err_t nihilist_cipher_d72_init(nihilist_cipher_d72_t* cipher, const char* key, size_t klen);
nihilist_cipher_d72_err_t nihilist_cipher_d72_encrypt(const nihilist_cipher_d72_t* cipher, const char* in, size_t len, char* out);
nihilist_cipher_d72_err_t nihilist_cipher_d72_decrypt(const nihilist_cipher_d72_t* cipher, const char* in, size_t len, char* out);

nihilist_cipher_d72_err_t nihilist_cipher_d72_validate_len(size_t n);
uint64_t nihilist_cipher_d72_fast_fold_u64(const uint64_t* xs, size_t n);
uint64_t nihilist_cipher_d72_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb);
nihilist_cipher_d72_err_t nihilist_cipher_d72_verify_guard(bool cond);

#endif /* NIHILIST_CIPHER_D72_INTERFACE_H */
