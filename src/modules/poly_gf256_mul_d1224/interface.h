#ifndef POLY_GF256_MUL_D1224_INTERFACE_H
#define POLY_GF256_MUL_D1224_INTERFACE_H

#include "types.h"
#include "errors.h"

uint8_t gf256_mul_d1224(uint8_t a, uint8_t b);
uint8_t gf256_inv_d1224(uint8_t a);

poly_gf256_mul_d1224_err_t poly_gf256_mul_d1224_validate_len(size_t n);
uint64_t poly_gf256_mul_d1224_fast_fold_u64(const uint64_t* xs, size_t n);
uint64_t poly_gf256_mul_d1224_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb);
poly_gf256_mul_d1224_err_t poly_gf256_mul_d1224_verify_guard(bool cond);

#endif /* POLY_GF256_MUL_D1224_INTERFACE_H */
