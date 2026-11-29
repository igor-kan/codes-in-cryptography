#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    uint64_t _pa[2] = {11ULL, 22ULL}, _pb[2] = {33ULL, 44ULL};
    assert(a5_1_lfsr_d62_parallel_fold_pair(_pa, 2, _pb, 2) != 0ULL);
    uint64_t key = 0x0f1e2d3c4b5a6978ULL;
    uint64_t seen[8];
    for (uint32_t frame = 0U; frame < 8U; ++frame) {
        a5_1_state_d62_t st;
        a5_1_init_d62(&st, key, frame);
        uint8_t ks[16];
        a5_1_keystream_d62(&st, ks, 16U);
        uint64_t acc = 0ULL;
        for (size_t i = 0U; i < 16U; ++i) acc = (acc * 131ULL) + ks[i];
        seen[frame] = acc;
        a5_1_state_d62_t st2;
        a5_1_init_d62(&st2, key, frame);
        uint8_t ks2[16];
        a5_1_keystream_d62(&st2, ks2, 16U);
        assert(memcmp(ks, ks2, 16U) == 0);
        assert(st.r1 < (1U << A5_1_R1_BITS));
        assert(st.r2 < (1U << A5_1_R2_BITS));
        assert(st.r3 < (1U << A5_1_R3_BITS));
    }
    for (uint32_t i = 0U; i < 8U; ++i) {
        for (uint32_t j = i + 1U; j < 8U; ++j) {
            assert(seen[i] != seen[j]);
        }
    }
    uint8_t src[24];
    uint8_t enc[24];
    uint8_t dec[24];
    for (size_t i = 0U; i < 24U; ++i) src[i] = (uint8_t)(i * 7U + 3U);
    a5_1_encrypt_d62(key, 5U, src, enc, 24U);
    a5_1_encrypt_d62(key, 5U, enc, dec, 24U);
    assert(memcmp(src, dec, 24U) == 0);
    return 0;
}
