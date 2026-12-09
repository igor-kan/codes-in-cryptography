#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(hill_cipher_d68_validate_len(1) == HILL_CIPHER_D68_OK);
    hill_cipher_d68_key_t key;
    assert(hill_cipher_d68_init(&key, 3, 3, 2, 5) == HILL_CIPHER_D68_OK);
    const char* pt = "HELP";
    char ct[8];
    char rt[8];
    assert(hill_cipher_d68_encrypt(&key, pt, 4U, ct) == HILL_CIPHER_D68_OK);
    assert(memcmp(ct, "HIAT", 4U) == 0);
    assert(hill_cipher_d68_decrypt(&key, ct, 4U, rt) == HILL_CIPHER_D68_OK);
    assert(memcmp(pt, rt, 4U) == 0);
    assert(hill_cipher_d68_encrypt(&key, pt, 3U, ct) == HILL_CIPHER_D68_ERR_INVALID);
    assert(hill_cipher_d68_init(&key, 0, 0, 0, 0) == HILL_CIPHER_D68_ERR_INVALID);
    assert(hill_cipher_d68_verify_guard(true) == HILL_CIPHER_D68_OK);
    return 0;
}
