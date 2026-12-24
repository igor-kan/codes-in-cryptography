#ifndef SHA512_SCHED_D1224_INTERFACE_H
#define SHA512_SCHED_D1224_INTERFACE_H

#include "types.h"
#include "errors.h"

void sha512_compress_d1224(uint64_t st[8], const uint8_t blk[128]);

sha512_sched_d1224_err_t sha512_sched_d1224_validate_len(size_t n);
uint64_t sha512_sched_d1224_fast_fold_u64(const uint64_t* xs, size_t n);
uint64_t sha512_sched_d1224_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb);
sha512_sched_d1224_err_t sha512_sched_d1224_verify_guard(bool cond);

#endif /* SHA512_SCHED_D1224_INTERFACE_H */
