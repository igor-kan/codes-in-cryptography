#ifndef XXTEA_BLOCK_D62_INTERFACE_H
#define XXTEA_BLOCK_D62_INTERFACE_H

#include "types.h"
#include "errors.h"

bool xxtea_encrypt_d62(uint32_t* v, size_t n, const uint32_t key[4]);
bool xxtea_decrypt_d62(uint32_t* v, size_t n, const uint32_t key[4]);

xxtea_block_d62_err_t xxtea_block_d62_validate_len(size_t n);
uint64_t xxtea_block_d62_fast_fold_u64(const uint64_t* xs, size_t n);
uint64_t xxtea_block_d62_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb);
xxtea_block_d62_err_t xxtea_block_d62_verify_guard(bool cond);

#endif /* XXTEA_BLOCK_D62_INTERFACE_H */
