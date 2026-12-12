#ifndef GRONFELD_CIPHER_D70_INTERFACE_H
#define GRONFELD_CIPHER_D70_INTERFACE_H

#include "types.h"
#include "errors.h"

gronfeld_cipher_d70_err_t gronfeld_cipher_d70_init(gronfeld_cipher_d70_t* cipher, const char* digits, size_t klen);
gronfeld_cipher_d70_err_t gronfeld_cipher_d70_encrypt(const gronfeld_cipher_d70_t* cipher, const char* in, size_t len, char* out);
gronfeld_cipher_d70_err_t gronfeld_cipher_d70_decrypt(const gronfeld_cipher_d70_t* cipher, const char* in, size_t len, char* out);

gronfeld_cipher_d70_err_t gronfeld_cipher_d70_validate_len(size_t n);
uint64_t gronfeld_cipher_d70_fast_fold_u64(const uint64_t* xs, size_t n);
uint64_t gronfeld_cipher_d70_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb);
gronfeld_cipher_d70_err_t gronfeld_cipher_d70_verify_guard(bool cond);

#endif /* GRONFELD_CIPHER_D70_INTERFACE_H */
