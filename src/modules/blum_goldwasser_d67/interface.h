#ifndef BLUM_GOLDWASSER_D67_INTERFACE_H
#define BLUM_GOLDWASSER_D67_INTERFACE_H

#include "types.h"
#include "errors.h"

blum_goldwasser_d67_err_t blum_goldwasser_d67_init(blum_goldwasser_d67_key_t* key, uint64_t p, uint64_t q);
blum_goldwasser_d67_err_t blum_goldwasser_d67_encrypt(const blum_goldwasser_d67_key_t* key, const uint8_t* in, size_t len, uint64_t seed, uint8_t* out, uint64_t* xout);
blum_goldwasser_d67_err_t blum_goldwasser_d67_decrypt(const blum_goldwasser_d67_key_t* key, const uint8_t* in, size_t len, uint64_t xfinal, uint8_t* out);

blum_goldwasser_d67_err_t blum_goldwasser_d67_validate_len(size_t n);
uint64_t blum_goldwasser_d67_fast_fold_u64(const uint64_t* xs, size_t n);
uint64_t blum_goldwasser_d67_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb);
blum_goldwasser_d67_err_t blum_goldwasser_d67_verify_guard(bool cond);

#endif /* BLUM_GOLDWASSER_D67_INTERFACE_H */
