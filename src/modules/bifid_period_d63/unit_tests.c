#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(bifid_period_d63_validate_len(1) == BIFID_PERIOD_D63_OK);
    bifid_square_d63_t sq;
    assert(bifid_set_key_d63(&sq, "MONARCHY"));
    assert(!bifid_set_key_d63(&sq, "BAD KEY"));
    char norm[32];
    size_t nn = bifid_normalize_d63("Attack at dawn!", norm, sizeof norm);
    assert(nn == 12U);
    assert(memcmp(norm, "ATTACKATDAWN", 12U) == 0);
    char enc[32];
    assert(bifid_encrypt_d63(&sq, "AX", 2U, 2U, enc, sizeof enc));
    assert(enc[0] == 'R' && enc[1] == 'S');
    char dec[32];
    assert(bifid_decrypt_d63(&sq, enc, 2U, 2U, dec, sizeof dec));
    assert(memcmp(dec, "AX", 2U) == 0);
    char id[32];
    assert(bifid_encrypt_d63(&sq, "HELLOWORLD", 10U, 1U, id, sizeof id));
    assert(memcmp(id, "HELLOWORLD", 10U) == 0);
    assert(bifid_decrypt_d63(&sq, id, 10U, 1U, dec, sizeof dec));
    assert(memcmp(dec, "HELLOWORLD", 10U) == 0);
    assert(!bifid_encrypt_d63(&sq, "AB1", 3U, 2U, enc, sizeof enc));
    assert(!bifid_encrypt_d63(&sq, "AB", 2U, 0U, enc, sizeof enc));
    assert(!bifid_encrypt_d63(&sq, "AB", 2U, 2U, enc, 1U));
    assert(!bifid_decrypt_d63(&sq, "AB", 2U, 2U, dec, 1U));
    assert(bifid_period_d63_verify_guard(true) == BIFID_PERIOD_D63_OK);
    return 0;
}
