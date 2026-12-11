#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    uint64_t _pa[2] = {11ULL, 22ULL}, _pb[2] = {33ULL, 44ULL};
    assert(fibonacci_lfsr_d69_parallel_fold_pair(_pa, 2, _pb, 2) != 0ULL);
    const uint16_t taps[4] = {0xB400U, 0x8016U, 0xD008U, 0x002DU};
    for (size_t t = 0U; t < 32U; ++t) {
        fibonacci_lfsr_d69_t ctx;
        uint16_t seed = (uint16_t)(t * 0x9E37U + 1U);
        assert(fibonacci_lfsr_d69_init(&ctx, seed, taps[t % 4U]) == FIBONACCI_LFSR_D69_OK);
        size_t len = (t % 24U) + 1U;
        uint8_t src[40];
        uint8_t enc[40];
        uint8_t dec[40];
        uint8_t ks[40];
        for (size_t i = 0U; i < len; ++i) src[i] = (uint8_t)(t * 31U + i * 17U);
        fibonacci_lfsr_d69_t ectx;
        assert(fibonacci_lfsr_d69_init(&ectx, seed, taps[t % 4U]) == FIBONACCI_LFSR_D69_OK);
        assert(fibonacci_lfsr_d69_crypt(&ectx, src, len, enc) == FIBONACCI_LFSR_D69_OK);
        fibonacci_lfsr_d69_t dctx;
        assert(fibonacci_lfsr_d69_init(&dctx, seed, taps[t % 4U]) == FIBONACCI_LFSR_D69_OK);
        assert(fibonacci_lfsr_d69_crypt(&dctx, enc, len, dec) == FIBONACCI_LFSR_D69_OK);
        assert(memcmp(src, dec, len) == 0);
        assert(fibonacci_lfsr_d69_stream(&ctx, len, ks) == FIBONACCI_LFSR_D69_OK);
        for (size_t i = 0U; i < len; ++i) assert(enc[i] == (uint8_t)(src[i] ^ ks[i]));
    }
    return 0;
}
