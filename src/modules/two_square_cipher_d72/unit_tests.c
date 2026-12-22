#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(two_square_cipher_d72_validate_len(1) == TWO_SQUARE_CIPHER_D72_OK);
    two_square_cipher_d72_t cipher;
    assert(two_square_cipher_d72_init(&cipher, "", 0U, "", 0U) == TWO_SQUARE_CIPHER_D72_OK);
    char ct[16];
    char rt[16];
    assert(two_square_cipher_d72_encrypt(&cipher, "HI", 2U, ct) == TWO_SQUARE_CIPHER_D72_OK);
    assert(memcmp(ct, "IH", 2U) == 0);
    assert(two_square_cipher_d72_decrypt(&cipher, ct, 2U, rt) == TWO_SQUARE_CIPHER_D72_OK);
    assert(memcmp(rt, "HI", 2U) == 0);
    assert(two_square_cipher_d72_encrypt(&cipher, "HELLO", 5U, rt) == TWO_SQUARE_CIPHER_D72_ERR_INVALID);
    assert(two_square_cipher_d72_init(&cipher, "K1", 2U, "", 0U) == TWO_SQUARE_CIPHER_D72_ERR_INVALID);
    assert(two_square_cipher_d72_encrypt(&cipher, "HI", 2U, rt) == TWO_SQUARE_CIPHER_D72_ERR_INVALID);
    assert(two_square_cipher_d72_init(&cipher, "PLAYFAIR", 8U, "EXAMPLE", 7U) == TWO_SQUARE_CIPHER_D72_OK);
    assert(two_square_cipher_d72_encrypt(&cipher, "HELLOWORLD", 10U, ct) == TWO_SQUARE_CIPHER_D72_OK);
    assert(two_square_cipher_d72_decrypt(&cipher, ct, 10U, rt) == TWO_SQUARE_CIPHER_D72_OK);
    assert(memcmp(rt, "HELLOWORLD", 10U) == 0);
    assert(two_square_cipher_d72_verify_guard(true) == TWO_SQUARE_CIPHER_D72_OK);
    return 0;
}
