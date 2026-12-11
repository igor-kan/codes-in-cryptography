#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(foursquare_cipher_d69_validate_len(1) == FOURSQUARE_CIPHER_D69_OK);
    foursquare_cipher_d69_t cipher;
    const char* alpha = "ABCDEFGHIKLMNOPQRSTUVWXYZ";
    assert(foursquare_cipher_d69_init(&cipher, alpha, 25U, alpha, 25U) == FOURSQUARE_CIPHER_D69_OK);
    const char* pt = "HELL";
    char ct[8];
    char rt[8];
    assert(foursquare_cipher_d69_encrypt(&cipher, pt, 4U, ct) == FOURSQUARE_CIPHER_D69_OK);
    assert(memcmp(ct, "KCLL", 4U) == 0);
    assert(foursquare_cipher_d69_decrypt(&cipher, ct, 4U, rt) == FOURSQUARE_CIPHER_D69_OK);
    assert(memcmp(pt, rt, 4U) == 0);
    assert(foursquare_cipher_d69_encrypt(&cipher, pt, 3U, ct) == FOURSQUARE_CIPHER_D69_ERR_INVALID);
    assert(foursquare_cipher_d69_init(&cipher, "", 0U, alpha, 25U) == FOURSQUARE_CIPHER_D69_ERR_BOUNDS);
    assert(foursquare_cipher_d69_verify_guard(true) == FOURSQUARE_CIPHER_D69_OK);
    return 0;
}
