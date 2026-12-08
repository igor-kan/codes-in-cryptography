#ifndef FELDMAN_VSS_D67_INTERFACE_H
#define FELDMAN_VSS_D67_INTERFACE_H

#include "types.h"
#include "errors.h"

feldman_vss_d67_err_t feldman_vss_d67_init(feldman_vss_d67_params_t* params, uint64_t group_p, uint64_t order_q, uint64_t base, uint32_t t, uint32_t n);
feldman_vss_d67_err_t feldman_vss_d67_split(const feldman_vss_d67_params_t* params, uint32_t secret, uint64_t seed, feldman_vss_d67_shares_t* shares, feldman_vss_d67_comms_t* comms);
feldman_vss_d67_err_t feldman_vss_d67_verify_share(const feldman_vss_d67_params_t* params, const feldman_vss_d67_comms_t* comms, uint32_t index, uint32_t share, bool* ok);
feldman_vss_d67_err_t feldman_vss_d67_reconstruct(const feldman_vss_d67_params_t* params, const uint32_t* indices, const uint32_t* values, size_t count, uint32_t* secret);

feldman_vss_d67_err_t feldman_vss_d67_validate_len(size_t n);
uint64_t feldman_vss_d67_fast_fold_u64(const uint64_t* xs, size_t n);
uint64_t feldman_vss_d67_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb);
feldman_vss_d67_err_t feldman_vss_d67_verify_guard(bool cond);

#endif /* FELDMAN_VSS_D67_INTERFACE_H */
