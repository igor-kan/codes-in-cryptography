#ifndef VIGENERE_D68_INTERFACE_H
#define VIGENERE_D68_INTERFACE_H

#include "types.h"
#include "errors.h"

vigenere_d68_err_t vigenere_d68_init(vigenere_d68_key_t* key, const char* k, size_t klen);
vigenere_d68_err_t vigenere_d68_encrypt(const vigenere_d68_key_t* key, const char* in, size_t len, char* out);
vigenere_d68_err_t vigenere_d68_decrypt(const vigenere_d68_key_t* key, const char* in, size_t len, char* out);

vigenere_d68_err_t vigenere_d68_validate_len(size_t n);
uint64_t vigenere_d68_fast_fold_u64(const uint64_t* xs, size_t n);
uint64_t vigenere_d68_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb);
vigenere_d68_err_t vigenere_d68_verify_guard(bool cond);

#endif /* VIGENERE_D68_INTERFACE_H */
