#ifndef FOURSQUARE_CIPHER_D69_INTERFACE_H
#define FOURSQUARE_CIPHER_D69_INTERFACE_H

#include "types.h"
#include "errors.h"

foursquare_cipher_d69_err_t foursquare_cipher_d69_init(foursquare_cipher_d69_t* cipher, const char* key1, size_t k1len, const char* key2, size_t k2len);
foursquare_cipher_d69_err_t foursquare_cipher_d69_encrypt(const foursquare_cipher_d69_t* cipher, const char* in, size_t len, char* out);
foursquare_cipher_d69_err_t foursquare_cipher_d69_decrypt(const foursquare_cipher_d69_t* cipher, const char* in, size_t len, char* out);

foursquare_cipher_d69_err_t foursquare_cipher_d69_validate_len(size_t n);
uint64_t foursquare_cipher_d69_fast_fold_u64(const uint64_t* xs, size_t n);
uint64_t foursquare_cipher_d69_parallel_fold_pair(const uint64_t* a, size_t na, const uint64_t* b, size_t nb);
foursquare_cipher_d69_err_t foursquare_cipher_d69_verify_guard(bool cond);

#endif /* FOURSQUARE_CIPHER_D69_INTERFACE_H */
