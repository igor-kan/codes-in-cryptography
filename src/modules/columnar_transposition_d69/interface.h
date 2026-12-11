#ifndef COLUMNAR_TRANSPOSITION_D69_INTERFACE_H
#define COLUMNAR_TRANSPOSITION_D69_INTERFACE_H

#include "types.h"
#include "errors.h"

columnar_transposition_d69_err_t columnar_transposition_d69_init(columnar_transposition_d69_t* cipher, const char* keyword, size_t klen);
columnar_transposition_d69_err_t columnar_transposition_d69_encrypt(const columnar_transposition_d69_t* cipher, const char* in, size_t len, char* out);
columnar_transposition_d69_err_t columnar_transposition_d69_decrypt(const columnar_transposition_d69_t* cipher, const char* in, size_t len, char* out);

columnar_transposition_d69_err_t columnar_transposition_d69_validate_len(size_t n);
uint64_t columnar_transposition_d69_fast_fold_u64(const uint64_t* xs, size_t n);
uint64_t columnar_transposition_d69_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb);
columnar_transposition_d69_err_t columnar_transposition_d69_verify_guard(bool cond);

#endif /* COLUMNAR_TRANSPOSITION_D69_INTERFACE_H */
