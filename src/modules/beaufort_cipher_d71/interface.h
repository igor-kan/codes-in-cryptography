#ifndef BEAUFORT_CIPHER_D71_INTERFACE_H
#define BEAUFORT_CIPHER_D71_INTERFACE_H

#include "types.h"
#include "errors.h"

beaufort_cipher_d71_err_t beaufort_cipher_d71_init(beaufort_cipher_d71_t* cipher, const char* key, size_t klen);
beaufort_cipher_d71_err_t beaufort_cipher_d71_encrypt(const beaufort_cipher_d71_t* cipher, const char* in, size_t len, char* out);
beaufort_cipher_d71_err_t beaufort_cipher_d71_decrypt(const beaufort_cipher_d71_t* cipher, const char* in, size_t len, char* out);

beaufort_cipher_d71_err_t beaufort_cipher_d71_validate_len(size_t n);
uint64_t beaufort_cipher_d71_fast_fold_u64(const uint64_t* xs, size_t n);
uint64_t beaufort_cipher_d71_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb);
beaufort_cipher_d71_err_t beaufort_cipher_d71_verify_guard(bool cond);

#endif /* BEAUFORT_CIPHER_D71_INTERFACE_H */
