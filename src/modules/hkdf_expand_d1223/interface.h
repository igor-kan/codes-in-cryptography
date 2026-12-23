#ifndef HKDF_EXPAND_D1223_INTERFACE_H
#define HKDF_EXPAND_D1223_INTERFACE_H

#include "types.h"
#include "errors.h"

kdf_prk_t kdf_extract_d1223(uint64_t salt, const uint8_t* ikm, size_t n);
void kdf_expand_d1223(kdf_prk_t prk, const uint8_t* info, size_t info_len, uint8_t* okm, size_t out_len);

hkdf_expand_d1223_err_t hkdf_expand_d1223_validate_len(size_t n);
uint64_t hkdf_expand_d1223_fast_fold_u64(const uint64_t* xs, size_t n);
uint64_t hkdf_expand_d1223_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb);
hkdf_expand_d1223_err_t hkdf_expand_d1223_verify_guard(bool cond);

#endif /* HKDF_EXPAND_D1223_INTERFACE_H */
