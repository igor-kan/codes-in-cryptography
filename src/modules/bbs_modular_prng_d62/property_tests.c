#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    uint64_t _pa[2] = {11ULL, 22ULL}, _pb[2] = {33ULL, 44ULL};
    assert(bbs_modular_prng_d62_parallel_fold_pair(_pa, 2, _pb, 2) != 0ULL);
    bbs_state_d62_t st;
    assert(bbs_init_d62(&st, 1000003ULL, 999983ULL, 7ULL));
    for (unsigned k = 0U; k < 16U; ++k) {
        uint64_t before = st.state;
        uint32_t bit = bbs_next_bit_d62(&st);
        assert(bit == (uint32_t)(before & 1ULL));
        uint64_t expect = (uint64_t)(((unsigned __int128)before * (unsigned __int128)before)
                                     % (unsigned __int128)st.modulus);
        assert(st.state == expect);
        assert(st.state < st.modulus);
    }
    bbs_state_d62_t bt;
    assert(bbs_init_d62(&bt, 1000003ULL, 999983ULL, 9ULL));
    uint32_t ones = 0U;
    for (unsigned i = 0U; i < 300U; ++i) ones += bbs_next_bit_d62(&bt);
    assert(ones > 100U && ones < 200U);
    assert(bbs_next_bits_d62(&bt, 0U) == 0U);
    uint32_t nib = bbs_next_bits_d62(&bt, 13U);
    assert(nib < (1U << 13));
    return 0;
}
