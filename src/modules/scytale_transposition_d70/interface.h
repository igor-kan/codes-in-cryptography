#ifndef SCYTALE_TRANSPOSITION_D70_INTERFACE_H
#define SCYTALE_TRANSPOSITION_D70_INTERFACE_H

#include "types.h"
#include "errors.h"

scytale_transposition_d70_err_t scytale_transposition_d70_init(scytale_transposition_d70_t* cipher, size_t cols);
scytale_transposition_d70_err_t scytale_transposition_d70_encrypt(const scytale_transposition_d70_t* cipher, const char* in, size_t len, char* out);
scytale_transposition_d70_err_t scytale_transposition_d70_decrypt(const scytale_transposition_d70_t* cipher, const char* in, size_t len, char* out);

scytale_transposition_d70_err_t scytale_transposition_d70_validate_len(size_t n);
uint64_t scytale_transposition_d70_fast_fold_u64(const uint64_t* xs, size_t n);
uint64_t scytale_transposition_d70_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb);
scytale_transposition_d70_err_t scytale_transposition_d70_verify_guard(bool cond);

#endif /* SCYTALE_TRANSPOSITION_D70_INTERFACE_H */
