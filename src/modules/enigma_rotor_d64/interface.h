#ifndef ENIGMA_ROTOR_D64_INTERFACE_H
#define ENIGMA_ROTOR_D64_INTERFACE_H

#include "types.h"
#include "errors.h"

void enigma_init_d64(enigma_d64_t* e, const uint8_t* plug_pairs, size_t pair_count);
void enigma_reset_d64(enigma_d64_t* e, uint8_t a, uint8_t b, uint8_t c);
void enigma_step_d64(enigma_d64_t* e);
int enigma_encrypt_char_d64(enigma_d64_t* e, int ch);
void enigma_encrypt_text_d64(enigma_d64_t* e, const char* in, char* out, size_t len);

enigma_rotor_d64_err_t enigma_rotor_d64_validate_len(size_t n);
uint64_t enigma_rotor_d64_fast_fold_u64(const uint64_t* xs, size_t n);
uint64_t enigma_rotor_d64_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb);
enigma_rotor_d64_err_t enigma_rotor_d64_verify_guard(bool cond);

#endif /* ENIGMA_ROTOR_D64_INTERFACE_H */
