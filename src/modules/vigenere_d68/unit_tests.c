#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(vigenere_d68_validate_len(1) == VIGENERE_D68_OK);
    vigenere_d68_key_t key;
    assert(vigenere_d68_init(&key, "LEMON", 5U) == VIGENERE_D68_OK);
    const char* pt = "ATTACKATDAWN";
    char ct[16];
    char rt[16];
    assert(vigenere_d68_encrypt(&key, pt, 12U, ct) == VIGENERE_D68_OK);
    assert(memcmp(ct, "LXFOPVEFRNHR", 12U) == 0);
    assert(vigenere_d68_decrypt(&key, ct, 12U, rt) == VIGENERE_D68_OK);
    assert(memcmp(pt, rt, 12U) == 0);
    assert(vigenere_d68_init(&key, "A1", 2U) == VIGENERE_D68_ERR_INVALID);
    assert(vigenere_d68_verify_guard(true) == VIGENERE_D68_OK);
    return 0;
}
