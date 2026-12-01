#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    uint64_t _pa[2] = {11ULL, 22ULL}, _pb[2] = {33ULL, 44ULL};
    assert(enigma_rotor_d64_parallel_fold_pair(_pa, 2, _pb, 2) != 0ULL);
    enigma_d64_t e;
    uint8_t plug[4] = {1U, 3U, 5U, 7U};
    enigma_init_d64(&e, plug, 2U);
    for (unsigned t = 0U; t < 12U; ++t) {
        char src[16];
        char enc[16];
        char dec[16];
        uint32_t s = 0xa5a50000U + t;
        for (size_t i = 0U; i < 16U; ++i) { s = s * 1664525U + 1013904223U; src[i] = (char)('A' + (s % 26U)); }
        uint8_t a = (uint8_t)(t % 26U);
        uint8_t b = (uint8_t)((t * 3U) % 26U);
        uint8_t c = (uint8_t)((t * 7U) % 26U);
        enigma_reset_d64(&e, a, b, c);
        enigma_encrypt_text_d64(&e, src, enc, 16U);
        enigma_reset_d64(&e, a, b, c);
        enigma_encrypt_text_d64(&e, enc, dec, 16U);
        assert(memcmp(src, dec, 16U) == 0);
        for (size_t i = 0U; i < 16U; ++i) assert(enc[i] != src[i]);
    }
    return 0;
}
