#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(scytale_transposition_d70_validate_len(1) == SCYTALE_TRANSPOSITION_D70_OK);
    scytale_transposition_d70_t cipher;
    assert(scytale_transposition_d70_init(&cipher, 3U) == SCYTALE_TRANSPOSITION_D70_OK);
    char ct[16];
    char rt[16];
    assert(scytale_transposition_d70_encrypt(&cipher, "ABCDEF", 6U, ct) == SCYTALE_TRANSPOSITION_D70_OK);
    assert(memcmp(ct, "ADBECF", 6U) == 0);
    assert(scytale_transposition_d70_decrypt(&cipher, ct, 6U, rt) == SCYTALE_TRANSPOSITION_D70_OK);
    assert(memcmp("ABCDEF", rt, 6U) == 0);
    assert(scytale_transposition_d70_init(&cipher, 0U) == SCYTALE_TRANSPOSITION_D70_ERR_BOUNDS);
    assert(scytale_transposition_d70_init(&cipher, 17U) == SCYTALE_TRANSPOSITION_D70_ERR_BOUNDS);
    assert(scytale_transposition_d70_verify_guard(true) == SCYTALE_TRANSPOSITION_D70_OK);
    return 0;
}
