#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(affine_cipher_d69_validate_len(1) == AFFINE_CIPHER_D69_OK);
    affine_cipher_d69_key_t key;
    assert(affine_cipher_d69_init(&key, 5, 8) == AFFINE_CIPHER_D69_OK);
    const char* pt = "AFFINE";
    char ct[8];
    char rt[8];
    assert(affine_cipher_d69_encrypt(&key, pt, 6U, ct) == AFFINE_CIPHER_D69_OK);
    assert(memcmp(ct, "IHHWVC", 6U) == 0);
    assert(affine_cipher_d69_decrypt(&key, ct, 6U, rt) == AFFINE_CIPHER_D69_OK);
    assert(memcmp(pt, rt, 6U) == 0);
    assert(affine_cipher_d69_init(&key, 2, 8) == AFFINE_CIPHER_D69_ERR_INVALID);
    assert(affine_cipher_d69_init(&key, 5, 26) == AFFINE_CIPHER_D69_ERR_BOUNDS);
    assert(affine_cipher_d69_verify_guard(true) == AFFINE_CIPHER_D69_OK);
    return 0;
}
