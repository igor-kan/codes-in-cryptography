#ifndef SCHNORR_ZKP_ID_D1223_INTERFACE_H
#define SCHNORR_ZKP_ID_D1223_INTERFACE_H

#include "types.h"
#include "errors.h"

uint64_t zkp_pow_d1223(uint64_t base, uint64_t exp);
schnorr_pf_t zkp_prove_d1223(uint64_t x, uint64_t k, uint64_t y, uint64_t msg);
bool zkp_verify_d1223(uint64_t y, uint64_t msg, schnorr_pf_t pf);

schnorr_zkp_id_d1223_err_t schnorr_zkp_id_d1223_validate_len(size_t n);
uint64_t schnorr_zkp_id_d1223_fast_fold_u64(const uint64_t* xs, size_t n);
uint64_t schnorr_zkp_id_d1223_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb);
schnorr_zkp_id_d1223_err_t schnorr_zkp_id_d1223_verify_guard(bool cond);

#endif /* SCHNORR_ZKP_ID_D1223_INTERFACE_H */
