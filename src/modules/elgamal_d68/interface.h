#ifndef ELGAMAL_D68_INTERFACE_H
#define ELGAMAL_D68_INTERFACE_H

#include "types.h"
#include "errors.h"

elgamal_d68_err_t elgamal_d68_init(elgamal_d68_key_t* key, uint64_t p, uint64_t g, uint64_t x);
elgamal_d68_err_t elgamal_d68_encrypt(const elgamal_d68_key_t* key, uint64_t msg, uint64_t k, elgamal_d68_cipher_t* out);
elgamal_d68_err_t elgamal_d68_decrypt(const elgamal_d68_key_t* key, const elgamal_d68_cipher_t* in, uint64_t* msg);

elgamal_d68_err_t elgamal_d68_validate_len(size_t n);
uint64_t elgamal_d68_fast_fold_u64(const uint64_t* xs, size_t n);
uint64_t elgamal_d68_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb);
elgamal_d68_err_t elgamal_d68_verify_guard(bool cond);

#endif /* ELGAMAL_D68_INTERFACE_H */
