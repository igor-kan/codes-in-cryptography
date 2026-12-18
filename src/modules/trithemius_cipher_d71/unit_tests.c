#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(trithemius_cipher_d71_validate_len(1) == TRITHEMIUS_CIPHER_D71_OK);
    trithemius_cipher_d71_t cipher;
    assert(trithemius_cipher_d71_init(&cipher, 0U) == TRITHEMIUS_CIPHER_D71_OK);
    char ct[16];
    char rt[16];
    assert(trithemius_cipher_d71_encrypt(&cipher, "HELLO", 5U, ct) == TRITHEMIUS_CIPHER_D71_OK);
    assert(memcmp(ct, "HFNOS", 5U) == 0);
    assert(trithemius_cipher_d71_decrypt(&cipher, ct, 5U, rt) == TRITHEMIUS_CIPHER_D71_OK);
    assert(memcmp(rt, "HELLO", 5U) == 0);
    assert(trithemius_cipher_d71_init(&cipher, 5U) == TRITHEMIUS_CIPHER_D71_OK);
    assert(trithemius_cipher_d71_encrypt(&cipher, "ABC", 3U, ct) == TRITHEMIUS_CIPHER_D71_OK);
    assert(memcmp(ct, "FHJ", 3U) == 0);
    assert(trithemius_cipher_d71_init(&cipher, 26U) == TRITHEMIUS_CIPHER_D71_ERR_BOUNDS);
    assert(trithemius_cipher_d71_encrypt(&cipher, "1", 1U, rt) == TRITHEMIUS_CIPHER_D71_ERR_INVALID);
    assert(trithemius_cipher_d71_verify_guard(true) == TRITHEMIUS_CIPHER_D71_OK);
    return 0;
}
