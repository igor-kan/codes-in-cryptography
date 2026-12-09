#ifndef HILL_CIPHER_D68_INTERFACE_H
#define HILL_CIPHER_D68_INTERFACE_H

#include "types.h"
#include "errors.h"

hill_cipher_d68_err_t hill_cipher_d68_init(hill_cipher_d68_key_t* key, int a, int b, int c, int d);
hill_cipher_d68_err_t hill_cipher_d68_encrypt(const hill_cipher_d68_key_t* key, const char* in, size_t len, char* out);
hill_cipher_d68_err_t hill_cipher_d68_decrypt(const hill_cipher_d68_key_t* key, const char* in, size_t len, char* out);

hill_cipher_d68_err_t hill_cipher_d68_validate_len(size_t n);
uint64_t hill_cipher_d68_fast_fold_u64(const uint64_t* xs, size_t n);
uint64_t hill_cipher_d68_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb);
hill_cipher_d68_err_t hill_cipher_d68_verify_guard(bool cond);

#endif /* HILL_CIPHER_D68_INTERFACE_H */
