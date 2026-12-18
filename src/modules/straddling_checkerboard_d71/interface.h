#ifndef STRADDLING_CHECKERBOARD_D71_INTERFACE_H
#define STRADDLING_CHECKERBOARD_D71_INTERFACE_H

#include "types.h"
#include "errors.h"

straddling_checkerboard_d71_err_t straddling_checkerboard_d71_init(straddling_checkerboard_d71_t* cipher, const char* key, size_t klen);
straddling_checkerboard_d71_err_t straddling_checkerboard_d71_encrypt(const straddling_checkerboard_d71_t* cipher, const char* in, size_t len, char* out, size_t* out_len);
straddling_checkerboard_d71_err_t straddling_checkerboard_d71_decrypt(const straddling_checkerboard_d71_t* cipher, const char* in, size_t len, char* out, size_t* out_len);

straddling_checkerboard_d71_err_t straddling_checkerboard_d71_validate_len(size_t n);
uint64_t straddling_checkerboard_d71_fast_fold_u64(const uint64_t* xs, size_t n);
uint64_t straddling_checkerboard_d71_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb);
straddling_checkerboard_d71_err_t straddling_checkerboard_d71_verify_guard(bool cond);

#endif /* STRADDLING_CHECKERBOARD_D71_INTERFACE_H */
