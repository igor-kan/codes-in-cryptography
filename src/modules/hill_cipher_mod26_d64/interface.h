#ifndef HILL_CIPHER_MOD26_D64_INTERFACE_H
#define HILL_CIPHER_MOD26_D64_INTERFACE_H

#include "types.h"
#include "errors.h"

hill_cipher_mod26_d64_err_t hill_set_key_d64(hill_key_d64_t* key, const int32_t values[9]);
void hill_encrypt_block_d64(const hill_key_d64_t* key, const uint8_t* in, uint8_t* out, size_t len);
void hill_decrypt_block_d64(const hill_key_d64_t* key, const uint8_t* in, uint8_t* out, size_t len);

hill_cipher_mod26_d64_err_t hill_cipher_mod26_d64_validate_len(size_t n);
uint64_t hill_cipher_mod26_d64_fast_fold_u64(const uint64_t* xs, size_t n);
uint64_t hill_cipher_mod26_d64_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb);
hill_cipher_mod26_d64_err_t hill_cipher_mod26_d64_verify_guard(bool cond);

#endif /* HILL_CIPHER_MOD26_D64_INTERFACE_H */
