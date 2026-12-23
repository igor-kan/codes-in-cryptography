#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(phillips_cipher_d73_validate_len(1) == PHILLIPS_CIPHER_D73_OK);
    phillips_cipher_d73_t cipher;
    assert(phillips_cipher_d73_init(&cipher, "KEY", 3U) == PHILLIPS_CIPHER_D73_OK);
    char ct[16];
    char rt[16];
    assert(phillips_cipher_d73_encrypt(&cipher, "HELLO", 5U, ct) == PHILLIPS_CIPHER_D73_OK);
    assert(memcmp(ct, "FCMNR", 5U) == 0);
    assert(phillips_cipher_d73_decrypt(&cipher, ct, 5U, rt) == PHILLIPS_CIPHER_D73_OK);
    assert(memcmp(rt, "HELLO", 5U) == 0);
    assert(phillips_cipher_d73_init(&cipher, "K1", 2U) == PHILLIPS_CIPHER_D73_ERR_INVALID);
    assert(phillips_cipher_d73_encrypt(&cipher, "A", 1U, rt) == PHILLIPS_CIPHER_D73_ERR_INVALID);
    assert(phillips_cipher_d73_init(&cipher, "A", 65U) == PHILLIPS_CIPHER_D73_ERR_BOUNDS);
    assert(phillips_cipher_d73_init(&cipher, "", 0U) == PHILLIPS_CIPHER_D73_OK);
    assert(phillips_cipher_d73_encrypt(&cipher, "A!", 2U, rt) == PHILLIPS_CIPHER_D73_ERR_INVALID);
    assert(phillips_cipher_d73_verify_guard(true) == PHILLIPS_CIPHER_D73_OK);
    return 0;
}
