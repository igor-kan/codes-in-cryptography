#ifndef PLAYFAIR_DIGRAPH_D63_INTERFACE_H
#define PLAYFAIR_DIGRAPH_D63_INTERFACE_H

#include "types.h"
#include "errors.h"

bool playfair_set_key_d63(playfair_square_d63_t* sq, const char* keyword);
size_t playfair_normalize_d63(const char* text, char* out, size_t cap);
bool playfair_encrypt_d63(const playfair_square_d63_t* sq, const char* plain, char* out, size_t cap, size_t* out_len);
bool playfair_decrypt_d63(const playfair_square_d63_t* sq, const char* cipher, size_t cipher_len, char* out, size_t cap, size_t* out_len);
int playfair_grid_pos_d63(const char grid[25], char c);

playfair_digraph_d63_err_t playfair_digraph_d63_validate_len(size_t n);
uint64_t playfair_digraph_d63_fast_fold_u64(const uint64_t* xs, size_t n);
uint64_t playfair_digraph_d63_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb);
playfair_digraph_d63_err_t playfair_digraph_d63_verify_guard(bool cond);

#endif /* PLAYFAIR_DIGRAPH_D63_INTERFACE_H */
