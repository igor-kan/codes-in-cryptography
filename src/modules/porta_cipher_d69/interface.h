#ifndef PORTA_CIPHER_D69_INTERFACE_H
#define PORTA_CIPHER_D69_INTERFACE_H

#include "types.h"
#include "errors.h"

porta_cipher_d69_err_t porta_cipher_d69_init(porta_cipher_d69_t* cipher, const char* keyword, size_t klen);
porta_cipher_d69_err_t porta_cipher_d69_encrypt(const porta_cipher_d69_t* cipher, const char* in, size_t len, char* out);
porta_cipher_d69_err_t porta_cipher_d69_decrypt(const porta_cipher_d69_t* cipher, const char* in, size_t len, char* out);

porta_cipher_d69_err_t porta_cipher_d69_validate_len(size_t n);
uint64_t porta_cipher_d69_fast_fold_u64(const uint64_t* xs, size_t n);
uint64_t porta_cipher_d69_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb);
porta_cipher_d69_err_t porta_cipher_d69_verify_guard(bool cond);

#endif /* PORTA_CIPHER_D69_INTERFACE_H */
