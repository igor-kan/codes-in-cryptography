#ifndef GUILLOU_QUISQUATER_D66_INTERFACE_H
#define GUILLOU_QUISQUATER_D66_INTERFACE_H

#include "types.h"
#include "errors.h"

guillou_quisquater_d66_err_t guillou_quisquater_d66_keygen(guillou_quisquater_d66_key_t* key, uint64_t p, uint64_t q, uint64_t e, uint64_t seed);
guillou_quisquater_d66_err_t guillou_quisquater_d66_sign(const guillou_quisquater_d66_key_t* key, const uint8_t* msg, size_t mlen, uint64_t seed, uint64_t* c_out, uint64_t* z_out);
guillou_quisquater_d66_err_t guillou_quisquater_d66_verify(const guillou_quisquater_d66_key_t* key, const uint8_t* msg, size_t mlen, uint64_t c, uint64_t z, bool* ok);

guillou_quisquater_d66_err_t guillou_quisquater_d66_validate_len(size_t n);
uint64_t guillou_quisquater_d66_fast_fold_u64(const uint64_t* xs, size_t n);
uint64_t guillou_quisquater_d66_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb);
guillou_quisquater_d66_err_t guillou_quisquater_d66_verify_guard(bool cond);

#endif /* GUILLOU_QUISQUATER_D66_INTERFACE_H */
