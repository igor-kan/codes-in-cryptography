#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    uint64_t _pa[2] = {11ULL, 22ULL}, _pb[2] = {33ULL, 44ULL};
    assert(playfair_digraph_d63_parallel_fold_pair(_pa, 2, _pb, 2) != 0ULL);
    playfair_square_d63_t sq;
    assert(playfair_set_key_d63(&sq, "SECURITY"));
    for (size_t len = 0U; len <= 40U; ++len) {
        char plain[41];
        for (size_t i = 0U; i < len; ++i) plain[i] = (char)('A' + (int)((i * 7U + len) % 26U));
        plain[len] = '\0';
        char enc[96];
        size_t elen = 0U;
        assert(playfair_encrypt_d63(&sq, plain, enc, sizeof enc, &elen));
        assert((elen & 1U) == 0U);
        for (size_t i = 0U; i < elen; ++i) assert(playfair_grid_pos_d63(sq.grid, enc[i]) >= 0);
        char dec[96];
        size_t dlen = 0U;
        assert(playfair_decrypt_d63(&sq, enc, elen, dec, sizeof dec, &dlen));
        assert(dlen == elen);
        char enc2[96];
        size_t elen2 = 0U;
        assert(playfair_encrypt_d63(&sq, dec, enc2, sizeof enc2, &elen2));
        assert(elen2 == elen);
        assert(memcmp(enc, enc2, elen) == 0);
    }
    char one[32];
    size_t one_len = 0U;
    char two[32];
    size_t two_len = 0U;
    assert(playfair_encrypt_d63(&sq, "ATTACKATDAWN", one, sizeof one, &one_len));
    assert(playfair_encrypt_d63(&sq, "ATTACKATDAWNX", two, sizeof two, &two_len));
    assert(one_len != two_len || memcmp(one, two, one_len) != 0);
    return 0;
}
