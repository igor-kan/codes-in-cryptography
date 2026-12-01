#ifndef BALLOON_KDF_D64_INTERFACE_H
#define BALLOON_KDF_D64_INTERFACE_H

#include "types.h"
#include "errors.h"

void balloon_kdf_d64(const uint8_t* password, size_t plen, const uint8_t* salt, size_t slen, uint8_t out[BALLOON_DIGEST_D64]);
uint32_t balloon_scratch_words_d64(void);

balloon_kdf_d64_err_t balloon_kdf_d64_validate_len(size_t n);
uint64_t balloon_kdf_d64_fast_fold_u64(const uint64_t* xs, size_t n);
uint64_t balloon_kdf_d64_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb);
balloon_kdf_d64_err_t balloon_kdf_d64_verify_guard(bool cond);

#endif /* BALLOON_KDF_D64_INTERFACE_H */
