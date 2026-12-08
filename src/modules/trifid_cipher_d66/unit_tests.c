#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(trifid_cipher_d66_validate_len(1) == TRIFID_CIPHER_D66_OK);
    trifid_cipher_d66_t cipher;
    assert(trifid_cipher_d66_init(&cipher, "TRIFID", 5U) == TRIFID_CIPHER_D66_OK);
    const char pt[] = "HELLOWORLDATTACK";
    char ct[24];
    char rt[24];
    assert(trifid_cipher_d66_encrypt(&cipher, pt, 16U, ct) == TRIFID_CIPHER_D66_OK);
    const char expect[] = "HKWXLVHSLLTRRYCK";
    assert(memcmp(ct, expect, 16U) == 0);
    assert(trifid_cipher_d66_decrypt(&cipher, ct, 16U, rt) == TRIFID_CIPHER_D66_OK);
    assert(memcmp(pt, rt, 16U) == 0);
    assert(trifid_cipher_d66_verify_guard(true) == TRIFID_CIPHER_D66_OK);
    return 0;
}
