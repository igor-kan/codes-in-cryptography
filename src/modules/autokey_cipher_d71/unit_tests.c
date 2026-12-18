#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(autokey_cipher_d71_validate_len(1) == AUTOKEY_CIPHER_D71_OK);
    autokey_cipher_d71_t cipher;
    assert(autokey_cipher_d71_init(&cipher, "QUEENLY", 7U) == AUTOKEY_CIPHER_D71_OK);
    char ct[16];
    char rt[16];
    assert(autokey_cipher_d71_encrypt(&cipher, "ATTACKATDAWN", 12U, ct) == AUTOKEY_CIPHER_D71_OK);
    assert(memcmp(ct, "QNXEPVYTWTWP", 12U) == 0);
    assert(autokey_cipher_d71_decrypt(&cipher, ct, 12U, rt) == AUTOKEY_CIPHER_D71_OK);
    assert(memcmp(rt, "ATTACKATDAWN", 12U) == 0);
    assert(autokey_cipher_d71_init(&cipher, "", 0U) == AUTOKEY_CIPHER_D71_ERR_BOUNDS);
    assert(autokey_cipher_d71_init(&cipher, "AB1", 3U) == AUTOKEY_CIPHER_D71_ERR_INVALID);
    assert(autokey_cipher_d71_init(&cipher, "KEY", 3U) == AUTOKEY_CIPHER_D71_OK);
    assert(autokey_cipher_d71_encrypt(&cipher, "A1", 2U, rt) == AUTOKEY_CIPHER_D71_ERR_INVALID);
    assert(autokey_cipher_d71_verify_guard(true) == AUTOKEY_CIPHER_D71_OK);
    return 0;
}
