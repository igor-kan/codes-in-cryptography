#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(myszkowski_transposition_d72_validate_len(1) == MYSZKOWSKI_TRANSPOSITION_D72_OK);
    myszkowski_transposition_d72_t cipher;
    assert(myszkowski_transposition_d72_init(&cipher, "BALL", 4U) == MYSZKOWSKI_TRANSPOSITION_D72_OK);
    char ct[16];
    char rt[16];
    assert(myszkowski_transposition_d72_encrypt(&cipher, "HELLOWORLD", 10U, ct) == MYSZKOWSKI_TRANSPOSITION_D72_OK);
    assert(memcmp(ct, "EWDHOLLLOR", 10U) == 0);
    assert(myszkowski_transposition_d72_decrypt(&cipher, ct, 10U, rt) == MYSZKOWSKI_TRANSPOSITION_D72_OK);
    assert(memcmp(rt, "HELLOWORLD", 10U) == 0);
    assert(myszkowski_transposition_d72_init(&cipher, "", 0U) == MYSZKOWSKI_TRANSPOSITION_D72_ERR_BOUNDS);
    assert(myszkowski_transposition_d72_init(&cipher, "B1", 2U) == MYSZKOWSKI_TRANSPOSITION_D72_ERR_INVALID);
    assert(myszkowski_transposition_d72_encrypt(&cipher, "A", 1U, rt) == MYSZKOWSKI_TRANSPOSITION_D72_ERR_INVALID);
    assert(myszkowski_transposition_d72_init(&cipher, "BALL", 4U) == MYSZKOWSKI_TRANSPOSITION_D72_OK);
    assert(myszkowski_transposition_d72_encrypt(&cipher, "HI!", 3U, rt) == MYSZKOWSKI_TRANSPOSITION_D72_ERR_INVALID);
    assert(myszkowski_transposition_d72_verify_guard(true) == MYSZKOWSKI_TRANSPOSITION_D72_OK);
    return 0;
}
