#ifndef WINTERNITZ_OTS_D65_INTERFACE_H
#define WINTERNITZ_OTS_D65_INTERFACE_H

#include "types.h"
#include "errors.h"

void wots_keygen_d65(wots_key_d65_t* key, const uint8_t seed[WOTS_N_D65]);
void wots_sign_d65(const wots_key_d65_t* key, const uint8_t* msg, size_t mlen, wots_sig_d65_t sig);
int wots_verify_d65(const wots_key_d65_t* key, const uint8_t* msg, size_t mlen, const wots_sig_d65_t sig);

winternitz_ots_d65_err_t winternitz_ots_d65_validate_len(size_t n);
uint64_t winternitz_ots_d65_fast_fold_u64(const uint64_t* xs, size_t n);
uint64_t winternitz_ots_d65_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb);
winternitz_ots_d65_err_t winternitz_ots_d65_verify_guard(bool cond);

#endif /* WINTERNITZ_OTS_D65_INTERFACE_H */
