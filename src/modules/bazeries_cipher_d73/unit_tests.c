#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(bazeries_cipher_d73_validate_len(1) == BAZERIES_CIPHER_D73_OK);
    bazeries_cipher_d73_t cipher;
    assert(bazeries_cipher_d73_init(&cipher, "", 0U, "31", 2U) == BAZERIES_CIPHER_D73_OK);
    char ct[32];
    char rt[16];
    assert(bazeries_cipher_d73_encrypt(&cipher, "HELLO", 5U, ct) == BAZERIES_CIPHER_D73_OK);
    assert(memcmp(ct, "1325313143", 10U) == 0);
    assert(bazeries_cipher_d73_decrypt(&cipher, ct, 10U, rt) == BAZERIES_CIPHER_D73_OK);
    assert(memcmp(rt, "HELLO", 5U) == 0);
    assert(bazeries_cipher_d73_init(&cipher, "KEY", 3U, "0", 1U) == BAZERIES_CIPHER_D73_ERR_INVALID);
    assert(bazeries_cipher_d73_init(&cipher, "KEY", 3U, "31", 2U) == BAZERIES_CIPHER_D73_OK);
    assert(bazeries_cipher_d73_decrypt(&cipher, "00", 2U, rt) == BAZERIES_CIPHER_D73_ERR_INVALID);
    assert(bazeries_cipher_d73_decrypt(&cipher, "1x", 2U, rt) == BAZERIES_CIPHER_D73_ERR_INVALID);
    assert(bazeries_cipher_d73_encrypt(&cipher, "AB!", 3U, ct) == BAZERIES_CIPHER_D73_ERR_INVALID);
    assert(bazeries_cipher_d73_init(&cipher, "K1", 2U, "31", 2U) == BAZERIES_CIPHER_D73_ERR_INVALID);
    assert(bazeries_cipher_d73_verify_guard(true) == BAZERIES_CIPHER_D73_OK);
    return 0;
}
