#ifndef BACONIAN_CIPHER_D70_INTERFACE_H
#define BACONIAN_CIPHER_D70_INTERFACE_H

#include "types.h"
#include "errors.h"

baconian_cipher_d70_err_t baconian_cipher_d70_init(baconian_cipher_d70_t* cipher);
baconian_cipher_d70_err_t baconian_cipher_d70_encrypt(const baconian_cipher_d70_t* cipher, const char* in, size_t len, char* out, size_t* out_len);
baconian_cipher_d70_err_t baconian_cipher_d70_decrypt(const baconian_cipher_d70_t* cipher, const char* in, size_t len, char* out, size_t* out_len);

baconian_cipher_d70_err_t baconian_cipher_d70_validate_len(size_t n);
uint64_t baconian_cipher_d70_fast_fold_u64(const uint64_t* xs, size_t n);
uint64_t baconian_cipher_d70_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb);
baconian_cipher_d70_err_t baconian_cipher_d70_verify_guard(bool cond);

#endif /* BACONIAN_CIPHER_D70_INTERFACE_H */
