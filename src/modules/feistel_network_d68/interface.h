#ifndef FEISTEL_NETWORK_D68_INTERFACE_H
#define FEISTEL_NETWORK_D68_INTERFACE_H

#include "types.h"
#include "errors.h"

feistel_network_d68_err_t feistel_network_d68_init(feistel_network_d68_t* ctx, const uint32_t* key, uint32_t rounds);
feistel_network_d68_err_t feistel_network_d68_encrypt(const feistel_network_d68_t* ctx, uint64_t block, uint64_t* out);
feistel_network_d68_err_t feistel_network_d68_decrypt(const feistel_network_d68_t* ctx, uint64_t block, uint64_t* out);

feistel_network_d68_err_t feistel_network_d68_validate_len(size_t n);
uint64_t feistel_network_d68_fast_fold_u64(const uint64_t* xs, size_t n);
uint64_t feistel_network_d68_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb);
feistel_network_d68_err_t feistel_network_d68_verify_guard(bool cond);

#endif /* FEISTEL_NETWORK_D68_INTERFACE_H */
