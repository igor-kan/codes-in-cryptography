#ifndef DH_KEY_EXCHANGE_D68_INTERFACE_H
#define DH_KEY_EXCHANGE_D68_INTERFACE_H

#include "types.h"
#include "errors.h"

dh_key_exchange_d68_err_t dh_key_exchange_d68_init(dh_key_exchange_d68_params_t* params, uint64_t p, uint64_t g);
dh_key_exchange_d68_err_t dh_key_exchange_d68_public(const dh_key_exchange_d68_params_t* params, uint64_t priv, uint64_t* pub);
dh_key_exchange_d68_err_t dh_key_exchange_d68_shared(const dh_key_exchange_d68_params_t* params, uint64_t priv, uint64_t peer_pub, uint64_t* secret);

dh_key_exchange_d68_err_t dh_key_exchange_d68_validate_len(size_t n);
uint64_t dh_key_exchange_d68_fast_fold_u64(const uint64_t* xs, size_t n);
uint64_t dh_key_exchange_d68_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb);
dh_key_exchange_d68_err_t dh_key_exchange_d68_verify_guard(bool cond);

#endif /* DH_KEY_EXCHANGE_D68_INTERFACE_H */
