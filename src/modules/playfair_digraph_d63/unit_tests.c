#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(playfair_digraph_d63_validate_len(1) == PLAYFAIR_DIGRAPH_D63_OK);
    playfair_square_d63_t sq;
    assert(playfair_set_key_d63(&sq, "MONARCHY"));
    assert(!playfair_set_key_d63(&sq, "BAD1KEY"));
    assert(!playfair_set_key_d63(NULL, "KEY"));
    char norm[32];
    size_t nn = playfair_normalize_d63("Hello, World!", norm, sizeof norm);
    assert(nn == 10U);
    assert(memcmp(norm, "HELLOWORLD", 10U) == 0);
    char enc[32];
    size_t elen = 0U;
    assert(playfair_encrypt_d63(&sq, "AX", enc, sizeof enc, &elen));
    assert(elen == 2U);
    assert(enc[0] == 'B' && enc[1] == 'A');
    char dec[32];
    size_t dlen = 0U;
    assert(playfair_decrypt_d63(&sq, enc, elen, dec, sizeof dec, &dlen));
    assert(dlen == 2U && memcmp(dec, "AX", 2U) == 0);
    assert(playfair_encrypt_d63(&sq, "HI", enc, sizeof enc, &elen));
    assert(enc[0] == 'B' && enc[1] == 'F');
    assert(playfair_encrypt_d63(&sq, "HELLO", enc, sizeof enc, &elen));
    assert(elen == 6U);
    assert(playfair_decrypt_d63(&sq, enc, elen, dec, sizeof dec, &dlen));
    assert(dlen == 6U);
    assert(playfair_encrypt_d63(&sq, "", enc, sizeof enc, &elen));
    assert(elen == 0U);
    assert(!playfair_decrypt_d63(&sq, "ABC", 3U, dec, sizeof dec, &dlen));
    assert(!playfair_encrypt_d63(&sq, "ABC", enc, 1U, &elen));
    assert(playfair_digraph_d63_verify_guard(true) == PLAYFAIR_DIGRAPH_D63_OK);
    return 0;
}
