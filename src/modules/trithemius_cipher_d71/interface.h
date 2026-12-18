#ifndef TRITHEMIUS_CIPHER_D71_INTERFACE_H
#define TRITHEMIUS_CIPHER_D71_INTERFACE_H

#include "types.h"
#include "errors.h"

trithemius_cipher_d71_err_t trithemius_cipher_d71_init(trithemius_cipher_d71_t* cipher, uint8_t start);
trithemius_cipher_d71_err_t trithemius_cipher_d71_encrypt(const trithemius_cipher_d71_t* cipher, const char* in, size_t len, char* out);
trithemius_cipher_d71_err_t trithemius_cipher_d71_decrypt(const trithemius_cipher_d71_t* cipher, const char* in, size_t len, char* out);

trithemius_cipher_d71_err_t trithemius_cipher_d71_validate_len(size_t n);
uint64_t trithemius_cipher_d71_fast_fold_u64(const uint64_t* xs, size_t n);
uint64_t trithemius_cipher_d71_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb);
trithemius_cipher_d71_err_t trithemius_cipher_d71_verify_guard(bool cond);

#endif /* TRITHEMIUS_CIPHER_D71_INTERFACE_H */
