#ifndef CHAOCIPHER_D73_INTERFACE_H
#define CHAOCIPHER_D73_INTERFACE_H

#include "types.h"
#include "errors.h"

chaocipher_d73_err_t chaocipher_d73_init(chaocipher_d73_t* cipher, const char* lkey, size_t llen, const char* rkey, size_t rlen);
chaocipher_d73_err_t chaocipher_d73_encrypt(const chaocipher_d73_t* cipher, const char* in, size_t len, char* out);
chaocipher_d73_err_t chaocipher_d73_decrypt(const chaocipher_d73_t* cipher, const char* in, size_t len, char* out);

chaocipher_d73_err_t chaocipher_d73_validate_len(size_t n);
uint64_t chaocipher_d73_fast_fold_u64(const uint64_t* xs, size_t n);
uint64_t chaocipher_d73_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb);
chaocipher_d73_err_t chaocipher_d73_verify_guard(bool cond);

#endif /* CHAOCIPHER_D73_INTERFACE_H */
