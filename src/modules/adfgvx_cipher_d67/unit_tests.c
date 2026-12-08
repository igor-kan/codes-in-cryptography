#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(adfgvx_cipher_d67_validate_len(1) == ADFGVX_CIPHER_D67_OK);
    adfgvx_cipher_d67_t cipher;
    assert(adfgvx_cipher_d67_init(&cipher, "CODES", "SECRET") == ADFGVX_CIPHER_D67_OK);
    assert(cipher.period == 6U);
    const char pt[] = "ATTACKAT1200";
    char ct[32];
    char rt[32];
    assert(adfgvx_cipher_d67_encrypt(&cipher, pt, 12U, ct) == ADFGVX_CIPHER_D67_OK);
    for (size_t i = 0U; i < 24U; ++i) {
        assert(ct[i] == 'A' || ct[i] == 'D' || ct[i] == 'F' || ct[i] == 'G' || ct[i] == 'V' || ct[i] == 'X');
    }
    assert(adfgvx_cipher_d67_decrypt(&cipher, ct, 24U, rt) == ADFGVX_CIPHER_D67_OK);
    assert(memcmp(pt, rt, 12U) == 0);
    adfgvx_cipher_d67_t other;
    assert(adfgvx_cipher_d67_init(&other, "CODES", "SECRE") == ADFGVX_CIPHER_D67_OK);
    char ct2[32];
    assert(adfgvx_cipher_d67_encrypt(&other, pt, 12U, ct2) == ADFGVX_CIPHER_D67_OK);
    assert(memcmp(ct, ct2, 24U) != 0);
    assert(adfgvx_cipher_d67_decrypt(&cipher, ct, 23U, rt) == ADFGVX_CIPHER_D67_ERR_INVALID);
    assert(adfgvx_cipher_d67_verify_guard(true) == ADFGVX_CIPHER_D67_OK);
    return 0;
}
