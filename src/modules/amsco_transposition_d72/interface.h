#ifndef AMSCO_TRANSPOSITION_D72_INTERFACE_H
#define AMSCO_TRANSPOSITION_D72_INTERFACE_H

#include "types.h"
#include "errors.h"

amsco_transposition_d72_err_t amsco_transposition_d72_init(amsco_transposition_d72_t* cipher, const char* key, size_t klen);
amsco_transposition_d72_err_t amsco_transposition_d72_encrypt(const amsco_transposition_d72_t* cipher, const char* in, size_t len, char* out);
amsco_transposition_d72_err_t amsco_transposition_d72_decrypt(const amsco_transposition_d72_t* cipher, const char* in, size_t len, char* out);

amsco_transposition_d72_err_t amsco_transposition_d72_validate_len(size_t n);
uint64_t amsco_transposition_d72_fast_fold_u64(const uint64_t* xs, size_t n);
uint64_t amsco_transposition_d72_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb);
amsco_transposition_d72_err_t amsco_transposition_d72_verify_guard(bool cond);

#endif /* AMSCO_TRANSPOSITION_D72_INTERFACE_H */
