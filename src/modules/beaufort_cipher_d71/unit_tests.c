#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(beaufort_cipher_d71_validate_len(1) == BEAUFORT_CIPHER_D71_OK);
    beaufort_cipher_d71_t cipher;
    assert(beaufort_cipher_d71_init(&cipher, "KEY", 3U) == BEAUFORT_CIPHER_D71_OK);
    char ct[16];
    char rt[16];
    assert(beaufort_cipher_d71_encrypt(&cipher, "HELLO", 5U, ct) == BEAUFORT_CIPHER_D71_OK);
    assert(memcmp(ct, "DANZQ", 5U) == 0);
    assert(beaufort_cipher_d71_decrypt(&cipher, ct, 5U, rt) == BEAUFORT_CIPHER_D71_OK);
    assert(memcmp(rt, "HELLO", 5U) == 0);
    assert(beaufort_cipher_d71_init(&cipher, "FORTIFICATION", 13U) == BEAUFORT_CIPHER_D71_OK);
    char ct2[24];
    char rt2[24];
    assert(beaufort_cipher_d71_encrypt(&cipher, "DEFENDTHEEASTWALL", 17U, ct2) == BEAUFORT_CIPHER_D71_OK);
    assert(memcmp(ct2, "CKMPVCPVWPIWUJOGI", 17U) == 0);
    assert(beaufort_cipher_d71_decrypt(&cipher, ct2, 17U, rt2) == BEAUFORT_CIPHER_D71_OK);
    assert(memcmp(rt2, "DEFENDTHEEASTWALL", 17U) == 0);
    assert(beaufort_cipher_d71_init(&cipher, "", 0U) == BEAUFORT_CIPHER_D71_ERR_BOUNDS);
    assert(beaufort_cipher_d71_init(&cipher, "K3Y", 3U) == BEAUFORT_CIPHER_D71_ERR_INVALID);
    assert(beaufort_cipher_d71_verify_guard(true) == BEAUFORT_CIPHER_D71_OK);
    return 0;
}
