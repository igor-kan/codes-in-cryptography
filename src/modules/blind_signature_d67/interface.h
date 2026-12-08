#ifndef BLIND_SIGNATURE_D67_INTERFACE_H
#define BLIND_SIGNATURE_D67_INTERFACE_H

#include "types.h"
#include "errors.h"

blind_signature_d67_err_t blind_signature_d67_init(blind_signature_d67_key_t* key, uint64_t p, uint64_t q, uint64_t e);
blind_signature_d67_err_t blind_signature_d67_blind(const blind_signature_d67_key_t* key, uint64_t msg, uint64_t r, uint64_t* blinded);
blind_signature_d67_err_t blind_signature_d67_sign(const blind_signature_d67_key_t* key, uint64_t blinded, uint64_t* sig);
blind_signature_d67_err_t blind_signature_d67_unblind(const blind_signature_d67_key_t* key, uint64_t sig, uint64_t r, uint64_t* out);
blind_signature_d67_err_t blind_signature_d67_verify(const blind_signature_d67_key_t* key, uint64_t msg, uint64_t sig, bool* ok);

blind_signature_d67_err_t blind_signature_d67_validate_len(size_t n);
uint64_t blind_signature_d67_fast_fold_u64(const uint64_t* xs, size_t n);
uint64_t blind_signature_d67_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb);
blind_signature_d67_err_t blind_signature_d67_verify_guard(bool cond);

#endif /* BLIND_SIGNATURE_D67_INTERFACE_H */
