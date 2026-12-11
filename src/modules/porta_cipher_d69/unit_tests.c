#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(porta_cipher_d69_validate_len(1) == PORTA_CIPHER_D69_OK);
    porta_cipher_d69_t cipher;
    assert(porta_cipher_d69_init(&cipher, "C", 1U) == PORTA_CIPHER_D69_OK);
    const char* pt = "ABCDEFGHIJKLM";
    char ct[16];
    char rt[16];
    assert(porta_cipher_d69_encrypt(&cipher, pt, 13U, ct) == PORTA_CIPHER_D69_OK);
    assert(memcmp(ct, "OPQRSTUVWXYZN", 13U) == 0);
    assert(porta_cipher_d69_decrypt(&cipher, ct, 13U, rt) == PORTA_CIPHER_D69_OK);
    assert(memcmp(pt, rt, 13U) == 0);
    assert(porta_cipher_d69_init(&cipher, "A", 1U) == PORTA_CIPHER_D69_OK);
    assert(porta_cipher_d69_encrypt(&cipher, pt, 13U, ct) == PORTA_CIPHER_D69_OK);
    assert(memcmp(ct, "NOPQRSTUVWXYZ", 13U) == 0);
    assert(porta_cipher_d69_init(&cipher, "", 0U) == PORTA_CIPHER_D69_ERR_BOUNDS);
    assert(porta_cipher_d69_init(&cipher, "C1", 2U) == PORTA_CIPHER_D69_ERR_INVALID);
    assert(porta_cipher_d69_verify_guard(true) == PORTA_CIPHER_D69_OK);
    return 0;
}
