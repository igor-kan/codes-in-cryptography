#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(homophonic_substitution_d72_validate_len(1) == HOMOPHONIC_SUBSTITUTION_D72_OK);
    homophonic_substitution_d72_t cipher;
    assert(homophonic_substitution_d72_init(&cipher, "", 0U) == HOMOPHONIC_SUBSTITUTION_D72_OK);
    char enc[16];
    char dec[8];
    size_t el = 0U;
    size_t dl = 0U;
    assert(homophonic_substitution_d72_encrypt(&cipher, "AB", 2U, enc, &el) == HOMOPHONIC_SUBSTITUTION_D72_OK);
    assert(el == 4U && memcmp(enc, "1122", 4U) == 0);
    assert(homophonic_substitution_d72_decrypt(&cipher, enc, el, dec, &dl) == HOMOPHONIC_SUBSTITUTION_D72_OK);
    assert(dl == 2U && memcmp(dec, "AB", 2U) == 0);
    assert(homophonic_substitution_d72_encrypt(&cipher, "AA", 2U, enc, &el) == HOMOPHONIC_SUBSTITUTION_D72_OK);
    assert(el == 4U && memcmp(enc, "1148", 4U) == 0);
    assert(homophonic_substitution_d72_decrypt(&cipher, "1", 1U, dec, &dl) == HOMOPHONIC_SUBSTITUTION_D72_ERR_INVALID && dl == 0U);
    assert(homophonic_substitution_d72_decrypt(&cipher, "00", 2U, dec, &dl) == HOMOPHONIC_SUBSTITUTION_D72_ERR_INVALID);
    assert(homophonic_substitution_d72_init(&cipher, "A1", 2U) == HOMOPHONIC_SUBSTITUTION_D72_ERR_INVALID);
    assert(homophonic_substitution_d72_encrypt(&cipher, "A", 1U, enc, &el) == HOMOPHONIC_SUBSTITUTION_D72_ERR_INVALID && el == 0U);
    assert(homophonic_substitution_d72_verify_guard(true) == HOMOPHONIC_SUBSTITUTION_D72_OK);
    return 0;
}
