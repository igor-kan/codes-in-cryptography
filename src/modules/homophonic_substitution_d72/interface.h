#ifndef HOMOPHONIC_SUBSTITUTION_D72_INTERFACE_H
#define HOMOPHONIC_SUBSTITUTION_D72_INTERFACE_H

#include "types.h"
#include "errors.h"

homophonic_substitution_d72_err_t homophonic_substitution_d72_init(homophonic_substitution_d72_t* cipher, const char* key, size_t klen);
homophonic_substitution_d72_err_t homophonic_substitution_d72_encrypt(const homophonic_substitution_d72_t* cipher, const char* in, size_t len, char* out, size_t* out_len);
homophonic_substitution_d72_err_t homophonic_substitution_d72_decrypt(const homophonic_substitution_d72_t* cipher, const char* in, size_t len, char* out, size_t* out_len);

homophonic_substitution_d72_err_t homophonic_substitution_d72_validate_len(size_t n);
uint64_t homophonic_substitution_d72_fast_fold_u64(const uint64_t* xs, size_t n);
uint64_t homophonic_substitution_d72_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb);
homophonic_substitution_d72_err_t homophonic_substitution_d72_verify_guard(bool cond);

#endif /* HOMOPHONIC_SUBSTITUTION_D72_INTERFACE_H */
