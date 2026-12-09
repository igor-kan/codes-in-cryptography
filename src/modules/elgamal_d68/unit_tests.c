#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(elgamal_d68_validate_len(1) == ELGAMAL_D68_OK);
    elgamal_d68_key_t key;
    assert(elgamal_d68_init(&key, 1000003ULL, 2ULL, 12345ULL) == ELGAMAL_D68_OK);
    elgamal_d68_cipher_t ct;
    uint64_t rt = 0U;
    uint64_t msg = 424242ULL;
    assert(elgamal_d68_encrypt(&key, msg, 777ULL, &ct) == ELGAMAL_D68_OK);
    assert(ct.c1 > 1U && ct.c1 < key.p);
    assert(ct.c2 > 0U && ct.c2 < key.p);
    assert(elgamal_d68_decrypt(&key, &ct, &rt) == ELGAMAL_D68_OK);
    assert(rt == msg);
    elgamal_d68_cipher_t ct2;
    uint64_t rt2 = 0U;
    assert(elgamal_d68_encrypt(&key, msg, 999ULL, &ct2) == ELGAMAL_D68_OK);
    assert(ct.c1 != ct2.c1 || ct.c2 != ct2.c2);
    assert(elgamal_d68_decrypt(&key, &ct2, &rt2) == ELGAMAL_D68_OK);
    assert(rt2 == msg);
    assert(elgamal_d68_init(&key, 1000003ULL, 2ULL, 0ULL) == ELGAMAL_D68_ERR_BOUNDS);
    assert(elgamal_d68_verify_guard(true) == ELGAMAL_D68_OK);
    return 0;
}
