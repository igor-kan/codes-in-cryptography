#ifndef GOLDWASSER_MICALI_D66_INTERFACE_H
#define GOLDWASSER_MICALI_D66_INTERFACE_H

#include "types.h"
#include "errors.h"

goldwasser_micali_d66_err_t goldwasser_micali_d66_init(goldwasser_micali_d66_key_t* key, uint64_t p, uint64_t q);
goldwasser_micali_d66_err_t goldwasser_micali_d66_encrypt(const goldwasser_micali_d66_key_t* key, const uint8_t* bits, size_t nbits, uint64_t seed, uint8_t* out, size_t out_cap, size_t* outlen);
goldwasser_micali_d66_err_t goldwasser_micali_d66_decrypt(const goldwasser_micali_d66_key_t* key, const uint8_t* in, size_t inlen, uint8_t* bits, size_t bits_cap, size_t* nbits);

goldwasser_micali_d66_err_t goldwasser_micali_d66_validate_len(size_t n);
uint64_t goldwasser_micali_d66_fast_fold_u64(const uint64_t* xs, size_t n);
uint64_t goldwasser_micali_d66_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb);
goldwasser_micali_d66_err_t goldwasser_micali_d66_verify_guard(bool cond);

#endif /* GOLDWASSER_MICALI_D66_INTERFACE_H */
