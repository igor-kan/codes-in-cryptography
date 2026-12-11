#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(columnar_transposition_d69_validate_len(1) == COLUMNAR_TRANSPOSITION_D69_OK);
    columnar_transposition_d69_t cipher;
    assert(columnar_transposition_d69_init(&cipher, "ZEBRAS", 6U) == COLUMNAR_TRANSPOSITION_D69_OK);
    const char* pt = "WEAREDISCOVEREDFLEEATONCE";
    char ct[32];
    char rt[32];
    assert(columnar_transposition_d69_encrypt(&cipher, pt, 25U, ct) == COLUMNAR_TRANSPOSITION_D69_OK);
    assert(memcmp(ct, "EVLNACDTESEAROFODEECWIREE", 25U) == 0);
    assert(columnar_transposition_d69_decrypt(&cipher, ct, 25U, rt) == COLUMNAR_TRANSPOSITION_D69_OK);
    assert(memcmp(pt, rt, 25U) == 0);
    assert(columnar_transposition_d69_init(&cipher, "", 0U) == COLUMNAR_TRANSPOSITION_D69_ERR_BOUNDS);
    assert(columnar_transposition_d69_init(&cipher, "ZEBRAS1", 7U) == COLUMNAR_TRANSPOSITION_D69_ERR_INVALID);
    assert(columnar_transposition_d69_verify_guard(true) == COLUMNAR_TRANSPOSITION_D69_OK);
    return 0;
}
