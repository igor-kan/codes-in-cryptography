#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(straddling_checkerboard_d71_validate_len(1) == STRADDLING_CHECKERBOARD_D71_OK);
    straddling_checkerboard_d71_t cipher;
    assert(straddling_checkerboard_d71_init(&cipher, "KEYWORD", 7U) == STRADDLING_CHECKERBOARD_D71_OK);
    char enc[32];
    char dec[16];
    size_t el = 0U;
    size_t dl = 0U;
    assert(straddling_checkerboard_d71_encrypt(&cipher, "HELLO", 5U, enc, &el) == STRADDLING_CHECKERBOARD_D71_OK);
    assert(el == 8U && memcmp(enc, "24127275", 8U) == 0);
    assert(straddling_checkerboard_d71_decrypt(&cipher, enc, el, dec, &dl) == STRADDLING_CHECKERBOARD_D71_OK);
    assert(dl == 5U && memcmp(dec, "HELLO", 5U) == 0);
    assert(straddling_checkerboard_d71_init(&cipher, "", 0U) == STRADDLING_CHECKERBOARD_D71_OK);
    assert(straddling_checkerboard_d71_encrypt(&cipher, "A", 1U, enc, &el) == STRADDLING_CHECKERBOARD_D71_OK);
    assert(el == 1U && enc[0] == '0');
    assert(straddling_checkerboard_d71_decrypt(&cipher, "2", 1U, dec, &dl) == STRADDLING_CHECKERBOARD_D71_ERR_INVALID && dl == 0U);
    assert(straddling_checkerboard_d71_decrypt(&cipher, "68", 2U, dec, &dl) == STRADDLING_CHECKERBOARD_D71_ERR_INVALID);
    assert(straddling_checkerboard_d71_decrypt(&cipher, "24x", 3U, dec, &dl) == STRADDLING_CHECKERBOARD_D71_ERR_INVALID);
    assert(straddling_checkerboard_d71_init(&cipher, "AB1", 3U) == STRADDLING_CHECKERBOARD_D71_ERR_INVALID);
    assert(straddling_checkerboard_d71_encrypt(&cipher, "A", 1U, enc, &el) == STRADDLING_CHECKERBOARD_D71_ERR_INVALID && el == 0U);
    assert(straddling_checkerboard_d71_verify_guard(true) == STRADDLING_CHECKERBOARD_D71_OK);
    return 0;
}
