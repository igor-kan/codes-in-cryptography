#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(nihilist_cipher_d72_validate_len(1) == NIHILIST_CIPHER_D72_OK);
    nihilist_cipher_d72_t cipher;
    assert(nihilist_cipher_d72_init(&cipher, "KEY", 3U) == NIHILIST_CIPHER_D72_OK);
    char ct[32];
    char rt[16];
    assert(nihilist_cipher_d72_encrypt(&cipher, "HELLO", 5U, ct) == NIHILIST_CIPHER_D72_OK);
    assert(memcmp(ct, "048030085056049", 15U) == 0);
    assert(nihilist_cipher_d72_decrypt(&cipher, ct, 15U, rt) == NIHILIST_CIPHER_D72_OK);
    assert(memcmp(rt, "HELLO", 5U) == 0);
    assert(nihilist_cipher_d72_init(&cipher, "", 0U) == NIHILIST_CIPHER_D72_ERR_BOUNDS);
    assert(nihilist_cipher_d72_init(&cipher, "K3Y", 3U) == NIHILIST_CIPHER_D72_ERR_INVALID);
    assert(nihilist_cipher_d72_encrypt(&cipher, "A", 1U, rt) == NIHILIST_CIPHER_D72_ERR_INVALID);
    assert(nihilist_cipher_d72_init(&cipher, "KEY", 3U) == NIHILIST_CIPHER_D72_OK);
    assert(nihilist_cipher_d72_decrypt(&cipher, "12", 2U, rt) == NIHILIST_CIPHER_D72_ERR_INVALID);
    assert(nihilist_cipher_d72_decrypt(&cipher, "000", 3U, rt) == NIHILIST_CIPHER_D72_ERR_INVALID);
    assert(nihilist_cipher_d72_decrypt(&cipher, "abc", 3U, rt) == NIHILIST_CIPHER_D72_ERR_INVALID);
    assert(nihilist_cipher_d72_encrypt(&cipher, "HELLO!", 6U, ct) == NIHILIST_CIPHER_D72_ERR_INVALID);
    assert(nihilist_cipher_d72_verify_guard(true) == NIHILIST_CIPHER_D72_OK);
    return 0;
}
