#ifndef CMAC_AES128_D62_INTERFACE_H
#define CMAC_AES128_D62_INTERFACE_H

#include "types.h"
#include "errors.h"

void aes128_encrypt_block_d62(const uint8_t key[16], const uint8_t in[16], uint8_t out[16]);
bool cmac_aes128_init_d62(cmac_aes128_ctx_d62_t* ctx, const uint8_t key[16]);
bool cmac_aes128_d62(const cmac_aes128_ctx_d62_t* ctx, const uint8_t* msg, size_t len, uint8_t tag[16]);

cmac_aes128_d62_err_t cmac_aes128_d62_validate_len(size_t n);
uint64_t cmac_aes128_d62_fast_fold_u64(const uint64_t* xs, size_t n);
uint64_t cmac_aes128_d62_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb);
cmac_aes128_d62_err_t cmac_aes128_d62_verify_guard(bool cond);

#endif /* CMAC_AES128_D62_INTERFACE_H */
