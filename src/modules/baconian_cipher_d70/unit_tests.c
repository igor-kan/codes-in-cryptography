#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(baconian_cipher_d70_validate_len(1) == BACONIAN_CIPHER_D70_OK);
    baconian_cipher_d70_t cipher;
    assert(baconian_cipher_d70_init(&cipher) == BACONIAN_CIPHER_D70_OK);
    char enc[32];
    char dec[16];
    size_t el = 0U;
    size_t dl = 0U;
    assert(baconian_cipher_d70_encrypt(&cipher, "ABC", 3U, enc, &el) == BACONIAN_CIPHER_D70_OK);
    assert(el == 15U);
    assert(memcmp(enc, "AAAAA", 5U) == 0);
    assert(memcmp(enc + 5U, "AAAAB", 5U) == 0);
    assert(memcmp(enc + 10U, "AAABA", 5U) == 0);
    assert(baconian_cipher_d70_decrypt(&cipher, enc, el, dec, &dl) == BACONIAN_CIPHER_D70_OK);
    assert(dl == 3U && memcmp(dec, "ABC", 3U) == 0);
    assert(baconian_cipher_d70_encrypt(&cipher, "a1", 2U, enc, &el) == BACONIAN_CIPHER_D70_ERR_INVALID);
    assert(baconian_cipher_d70_decrypt(&cipher, "AAAA", 4U, dec, &dl) == BACONIAN_CIPHER_D70_ERR_INVALID);
    assert(baconian_cipher_d70_verify_guard(true) == BACONIAN_CIPHER_D70_OK);
    return 0;
}
