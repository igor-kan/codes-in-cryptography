#ifndef AFFINE_CIPHER_D69_INTERFACE_H
#define AFFINE_CIPHER_D69_INTERFACE_H

#include "types.h"
#include "errors.h"

affine_cipher_d69_err_t affine_cipher_d69_init(affine_cipher_d69_key_t* key, int a, int b);
affine_cipher_d69_err_t affine_cipher_d69_encrypt(const affine_cipher_d69_key_t* key, const char* in, size_t len, char* out);
affine_cipher_d69_err_t affine_cipher_d69_decrypt(const affine_cipher_d69_key_t* key, const char* in, size_t len, char* out);

affine_cipher_d69_err_t affine_cipher_d69_validate_len(size_t n);
uint64_t affine_cipher_d69_fast_fold_u64(const uint64_t* xs, size_t n);
uint64_t affine_cipher_d69_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb);
affine_cipher_d69_err_t affine_cipher_d69_verify_guard(bool cond);

#endif /* AFFINE_CIPHER_D69_INTERFACE_H */
