#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(gronfeld_cipher_d70_validate_len(1) == GRONFELD_CIPHER_D70_OK);
    gronfeld_cipher_d70_t cipher;
    assert(gronfeld_cipher_d70_init(&cipher, "31415", 5U) == GRONFELD_CIPHER_D70_OK);
    const char* pt = "GRONFELD";
    char ct[16];
    char rt[16];
    assert(gronfeld_cipher_d70_encrypt(&cipher, pt, 8U, ct) == GRONFELD_CIPHER_D70_OK);
    assert(memcmp(ct, "JSSOKHMH", 8U) == 0);
    assert(gronfeld_cipher_d70_decrypt(&cipher, ct, 8U, rt) == GRONFELD_CIPHER_D70_OK);
    assert(memcmp(pt, rt, 8U) == 0);
    assert(gronfeld_cipher_d70_init(&cipher, "", 0U) == GRONFELD_CIPHER_D70_ERR_BOUNDS);
    assert(gronfeld_cipher_d70_init(&cipher, "31a", 3U) == GRONFELD_CIPHER_D70_ERR_INVALID);
    assert(gronfeld_cipher_d70_verify_guard(true) == GRONFELD_CIPHER_D70_OK);
    return 0;
}
