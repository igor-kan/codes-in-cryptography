#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    uint64_t _pa[2] = {11ULL, 22ULL}, _pb[2] = {33ULL, 44ULL};
    assert(bifid_period_d63_parallel_fold_pair(_pa, 2, _pb, 2) != 0ULL);
    bifid_square_d63_t sq;
    assert(bifid_set_key_d63(&sq, "BIFIDKEY"));
    for (size_t period = 1U; period <= 8U; ++period) {
        for (size_t len = 0U; len <= 24U; ++len) {
            char text[25];
            for (size_t i = 0U; i < len; ++i) {
                char ch = (char)('A' + (int)((i * 5U + period * 3U) % 26U));
                text[i] = ch == 'J' ? 'I' : ch;
            }
            char enc[25];
            char dec[25];
            assert(bifid_encrypt_d63(&sq, text, len, period, enc, sizeof enc));
            assert(bifid_decrypt_d63(&sq, enc, len, period, dec, sizeof dec));
            assert(memcmp(text, dec, len) == 0);
            for (size_t i = 0U; i < len; ++i) assert(bifid_grid_pos_d63(sq.grid, enc[i]) >= 0);
            if (period == 1U) assert(memcmp(text, enc, len) == 0);
            char again[25];
            assert(bifid_encrypt_d63(&sq, text, len, period, again, sizeof again));
            assert(memcmp(enc, again, len) == 0);
        }
    }
    char p3[16];
    char p5[16];
    assert(bifid_encrypt_d63(&sq, "ATTACKATDAWN", 12U, 3U, p3, sizeof p3));
    assert(bifid_encrypt_d63(&sq, "ATTACKATDAWN", 12U, 5U, p5, sizeof p5));
    assert(memcmp(p3, p5, 12U) != 0);
    return 0;
}
