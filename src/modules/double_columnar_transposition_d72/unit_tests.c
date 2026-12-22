#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(double_columnar_transposition_d72_validate_len(1) == DOUBLE_COLUMNAR_TRANSPOSITION_D72_OK);
    double_columnar_transposition_d72_t cipher;
    assert(double_columnar_transposition_d72_init(&cipher, "BA", 2U, "C", 1U) == DOUBLE_COLUMNAR_TRANSPOSITION_D72_OK);
    char ct[16];
    char rt[16];
    assert(double_columnar_transposition_d72_encrypt(&cipher, "HELLOWORLD", 10U, ct) == DOUBLE_COLUMNAR_TRANSPOSITION_D72_OK);
    assert(memcmp(ct, "ELWRDHLOOL", 10U) == 0);
    assert(double_columnar_transposition_d72_decrypt(&cipher, ct, 10U, rt) == DOUBLE_COLUMNAR_TRANSPOSITION_D72_OK);
    assert(memcmp(rt, "HELLOWORLD", 10U) == 0);
    assert(double_columnar_transposition_d72_init(&cipher, "", 0U, "A", 1U) == DOUBLE_COLUMNAR_TRANSPOSITION_D72_ERR_BOUNDS);
    assert(double_columnar_transposition_d72_init(&cipher, "A", 1U, "B1", 2U) == DOUBLE_COLUMNAR_TRANSPOSITION_D72_ERR_INVALID);
    assert(double_columnar_transposition_d72_encrypt(&cipher, "A", 1U, rt) == DOUBLE_COLUMNAR_TRANSPOSITION_D72_ERR_INVALID);
    assert(double_columnar_transposition_d72_init(&cipher, "KEY", 3U, "WORD", 4U) == DOUBLE_COLUMNAR_TRANSPOSITION_D72_OK);
    assert(double_columnar_transposition_d72_encrypt(&cipher, "AB!", 3U, rt) == DOUBLE_COLUMNAR_TRANSPOSITION_D72_ERR_INVALID);
    assert(double_columnar_transposition_d72_verify_guard(true) == DOUBLE_COLUMNAR_TRANSPOSITION_D72_OK);
    return 0;
}
