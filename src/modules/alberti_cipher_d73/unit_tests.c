#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(alberti_cipher_d73_validate_len(1) == ALBERTI_CIPHER_D73_OK);
    alberti_cipher_d73_t cipher;
    assert(alberti_cipher_d73_init(&cipher, "KEY", 3U, 2U) == ALBERTI_CIPHER_D73_OK);
    char ct[16];
    char rt[16];
    assert(alberti_cipher_d73_encrypt(&cipher, "HELLO", 5U, ct) == ALBERTI_CIPHER_D73_OK);
    assert(memcmp(ct, "FBLLP", 5U) == 0);
    assert(alberti_cipher_d73_decrypt(&cipher, ct, 5U, rt) == ALBERTI_CIPHER_D73_OK);
    assert(memcmp(rt, "HELLO", 5U) == 0);
    assert(alberti_cipher_d73_init(&cipher, "KEY", 3U, 0U) == ALBERTI_CIPHER_D73_ERR_BOUNDS);
    assert(alberti_cipher_d73_init(&cipher, "KEY", 3U, 33U) == ALBERTI_CIPHER_D73_ERR_BOUNDS);
    assert(alberti_cipher_d73_init(&cipher, "K1", 2U, 4U) == ALBERTI_CIPHER_D73_ERR_INVALID);
    assert(alberti_cipher_d73_encrypt(&cipher, "A", 1U, rt) == ALBERTI_CIPHER_D73_ERR_INVALID);
    assert(alberti_cipher_d73_init(&cipher, "", 0U, 1U) == ALBERTI_CIPHER_D73_OK);
    assert(alberti_cipher_d73_encrypt(&cipher, "A!", 2U, rt) == ALBERTI_CIPHER_D73_ERR_INVALID);
    assert(alberti_cipher_d73_verify_guard(true) == ALBERTI_CIPHER_D73_OK);
    return 0;
}
