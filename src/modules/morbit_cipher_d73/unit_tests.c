#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(morbit_cipher_d73_validate_len(1) == MORBIT_CIPHER_D73_OK);
    morbit_cipher_d73_t cipher;
    assert(morbit_cipher_d73_init(&cipher, "", 0U) == MORBIT_CIPHER_D73_OK);
    char enc[16];
    char dec[8];
    size_t el = 0U;
    size_t dl = 0U;
    assert(morbit_cipher_d73_encrypt(&cipher, "E", 1U, enc, &el) == MORBIT_CIPHER_D73_OK);
    assert(el == 1U && enc[0] == '3');
    assert(morbit_cipher_d73_decrypt(&cipher, enc, el, dec, &dl) == MORBIT_CIPHER_D73_OK);
    assert(dl == 1U && dec[0] == 'E');
    assert(morbit_cipher_d73_encrypt(&cipher, "C", 1U, enc, &el) == MORBIT_CIPHER_D73_OK);
    assert(el == 2U && memcmp(enc, "44", 2U) == 0);
    assert(morbit_cipher_d73_encrypt(&cipher, "HI", 2U, enc, &el) == MORBIT_CIPHER_D73_OK);
    assert(el == 4U && memcmp(enc, "1173", 4U) == 0);
    assert(morbit_cipher_d73_decrypt(&cipher, enc, el, dec, &dl) == MORBIT_CIPHER_D73_OK);
    assert(dl == 2U && memcmp(dec, "HI", 2U) == 0);
    assert(morbit_cipher_d73_decrypt(&cipher, "0", 1U, dec, &dl) == MORBIT_CIPHER_D73_ERR_INVALID && dl == 0U);
    assert(morbit_cipher_d73_decrypt(&cipher, "x", 1U, dec, &dl) == MORBIT_CIPHER_D73_ERR_INVALID);
    assert(morbit_cipher_d73_init(&cipher, "A1", 2U) == MORBIT_CIPHER_D73_ERR_INVALID);
    assert(morbit_cipher_d73_encrypt(&cipher, "A", 1U, enc, &el) == MORBIT_CIPHER_D73_ERR_INVALID && el == 0U);
    assert(morbit_cipher_d73_init(&cipher, "MORBIT", 6U) == MORBIT_CIPHER_D73_OK);
    assert(morbit_cipher_d73_encrypt(&cipher, "A!", 2U, enc, &el) == MORBIT_CIPHER_D73_ERR_INVALID);
    assert(morbit_cipher_d73_verify_guard(true) == MORBIT_CIPHER_D73_OK);
    return 0;
}
