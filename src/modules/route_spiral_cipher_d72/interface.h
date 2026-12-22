#ifndef ROUTE_SPIRAL_CIPHER_D72_INTERFACE_H
#define ROUTE_SPIRAL_CIPHER_D72_INTERFACE_H

#include "types.h"
#include "errors.h"

route_spiral_cipher_d72_err_t route_spiral_cipher_d72_init(route_spiral_cipher_d72_t* cipher, uint8_t cols);
route_spiral_cipher_d72_err_t route_spiral_cipher_d72_encrypt(const route_spiral_cipher_d72_t* cipher, const char* in, size_t len, char* out);
route_spiral_cipher_d72_err_t route_spiral_cipher_d72_decrypt(const route_spiral_cipher_d72_t* cipher, const char* in, size_t len, char* out);

route_spiral_cipher_d72_err_t route_spiral_cipher_d72_validate_len(size_t n);
uint64_t route_spiral_cipher_d72_fast_fold_u64(const uint64_t* xs, size_t n);
uint64_t route_spiral_cipher_d72_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb);
route_spiral_cipher_d72_err_t route_spiral_cipher_d72_verify_guard(bool cond);

#endif /* ROUTE_SPIRAL_CIPHER_D72_INTERFACE_H */
