#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(enigma_rotor_d64_validate_len(1) == ENIGMA_ROTOR_D64_OK);
    enigma_d64_t e;
    uint8_t plug[6] = {0U, 4U, 10U, 14U, 20U, 24U};
    enigma_init_d64(&e, plug, 3U);
    enigma_reset_d64(&e, 0U, 0U, 0U);
    char plain[10] = {'H','E','L','L','O','W','O','R','L','D'};
    char enc[10];
    char dec[10];
    enigma_encrypt_text_d64(&e, plain, enc, 10U);
    assert(memcmp(plain, enc, 10U) != 0);
    enigma_reset_d64(&e, 0U, 0U, 0U);
    enigma_encrypt_text_d64(&e, enc, dec, 10U);
    assert(memcmp(plain, dec, 10U) == 0);
    for (int c = 'A'; c <= 'Z'; ++c) {
        enigma_reset_d64(&e, 0U, 0U, 0U);
        int r = enigma_encrypt_char_d64(&e, c);
        assert(r != c);
        assert(r >= 'A' && r <= 'Z');
    }
    enigma_reset_d64(&e, 0U, 0U, 0U);
    enigma_step_d64(&e);
    assert(e.pos[0] == 1U);
    assert(enigma_rotor_d64_verify_guard(true) == ENIGMA_ROTOR_D64_OK);
    return 0;
}
