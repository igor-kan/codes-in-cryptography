#ifndef TWO_SQUARE_CIPHER_D72_INTERFACE_H
#define TWO_SQUARE_CIPHER_D72_INTERFACE_H

#include "types.h"
#include "errors.h"

two_square_cipher_d72_err_t two_square_cipher_d72_init(two_square_cipher_d72_t* cipher, const char* key1, size_t klen1, const char* key2, size_t klen2);
two_square_cipher_d72_err_t two_square_cipher_d72_encrypt(const two_square_cipher_d72_t* cipher, const char* in, size_t len, char* out);
two_square_cipher_d72_err_t two_square_cipher_d72_decrypt(const two_square_cipher_d72_t* cipher, const char* in, size_t len, char* out);

two_square_cipher_d72_err_t two_square_cipher_d72_validate_len(size_t n);
uint64_t two_square_cipher_d72_fast_fold_u64(const uint64_t* xs, size_t n);
uint64_t two_square_cipher_d72_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb);
two_square_cipher_d72_err_t two_square_cipher_d72_verify_guard(bool cond);

#endif /* TWO_SQUARE_CIPHER_D72_INTERFACE_H */
