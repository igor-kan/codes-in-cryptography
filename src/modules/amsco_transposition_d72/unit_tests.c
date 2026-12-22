#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(amsco_transposition_d72_validate_len(1) == AMSCO_TRANSPOSITION_D72_OK);
    amsco_transposition_d72_t cipher;
    assert(amsco_transposition_d72_init(&cipher, "BA", 2U) == AMSCO_TRANSPOSITION_D72_OK);
    char ct[16];
    char rt[16];
    assert(amsco_transposition_d72_encrypt(&cipher, "HELLOWORLDX", 11U, ct) == AMSCO_TRANSPOSITION_D72_OK);
    assert(memcmp(ct, "ELOWRLXHLOD", 11U) == 0);
    assert(amsco_transposition_d72_decrypt(&cipher, ct, 11U, rt) == AMSCO_TRANSPOSITION_D72_OK);
    assert(memcmp(rt, "HELLOWORLDX", 11U) == 0);
    assert(amsco_transposition_d72_init(&cipher, "", 0U) == AMSCO_TRANSPOSITION_D72_ERR_BOUNDS);
    assert(amsco_transposition_d72_init(&cipher, "B1", 2U) == AMSCO_TRANSPOSITION_D72_ERR_INVALID);
    assert(amsco_transposition_d72_encrypt(&cipher, "A", 1U, rt) == AMSCO_TRANSPOSITION_D72_ERR_INVALID);
    assert(amsco_transposition_d72_init(&cipher, "KEY", 3U) == AMSCO_TRANSPOSITION_D72_OK);
    assert(amsco_transposition_d72_encrypt(&cipher, "AB!", 3U, rt) == AMSCO_TRANSPOSITION_D72_ERR_INVALID);
    assert(amsco_transposition_d72_verify_guard(true) == AMSCO_TRANSPOSITION_D72_OK);
    return 0;
}
