#ifndef DOUBLE_COLUMNAR_TRANSPOSITION_D72_INTERFACE_H
#define DOUBLE_COLUMNAR_TRANSPOSITION_D72_INTERFACE_H

#include "types.h"
#include "errors.h"

double_columnar_transposition_d72_err_t double_columnar_transposition_d72_init(double_columnar_transposition_d72_t* cipher, const char* key1, size_t klen1, const char* key2, size_t klen2);
double_columnar_transposition_d72_err_t double_columnar_transposition_d72_encrypt(const double_columnar_transposition_d72_t* cipher, const char* in, size_t len, char* out);
double_columnar_transposition_d72_err_t double_columnar_transposition_d72_decrypt(const double_columnar_transposition_d72_t* cipher, const char* in, size_t len, char* out);

double_columnar_transposition_d72_err_t double_columnar_transposition_d72_validate_len(size_t n);
uint64_t double_columnar_transposition_d72_fast_fold_u64(const uint64_t* xs, size_t n);
uint64_t double_columnar_transposition_d72_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb);
double_columnar_transposition_d72_err_t double_columnar_transposition_d72_verify_guard(bool cond);

#endif /* DOUBLE_COLUMNAR_TRANSPOSITION_D72_INTERFACE_H */
