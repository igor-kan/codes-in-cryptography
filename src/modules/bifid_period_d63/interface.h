#ifndef BIFID_PERIOD_D63_INTERFACE_H
#define BIFID_PERIOD_D63_INTERFACE_H

#include "types.h"
#include "errors.h"

bool bifid_set_key_d63(bifid_square_d63_t* sq, const char* keyword);
size_t bifid_normalize_d63(const char* text, char* out, size_t cap);
bool bifid_encrypt_d63(const bifid_square_d63_t* sq, const char* text, size_t len, size_t period, char* out, size_t cap);
bool bifid_decrypt_d63(const bifid_square_d63_t* sq, const char* text, size_t len, size_t period, char* out, size_t cap);
int bifid_grid_pos_d63(const char grid[25], char c);

bifid_period_d63_err_t bifid_period_d63_validate_len(size_t n);
uint64_t bifid_period_d63_fast_fold_u64(const uint64_t* xs, size_t n);
uint64_t bifid_period_d63_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb);
bifid_period_d63_err_t bifid_period_d63_verify_guard(bool cond);

#endif /* BIFID_PERIOD_D63_INTERFACE_H */
