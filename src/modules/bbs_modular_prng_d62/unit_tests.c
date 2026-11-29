#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(bbs_modular_prng_d62_validate_len(1) == BBS_MODULAR_PRNG_D62_OK);
    bbs_state_d62_t st;
    assert(bbs_init_d62(&st, 1000003ULL, 999983ULL, 42ULL));
    assert(st.modulus == 1000003ULL * 999983ULL);
    uint64_t u1 = bbs_next_u64_d62(&st);
    bbs_state_d62_t st2;
    assert(bbs_init_d62(&st2, 1000003ULL, 999983ULL, 42ULL));
    uint64_t u2 = bbs_next_u64_d62(&st2);
    assert(u1 == u2);
    assert(st.state == st2.state);
    assert(st.state < st.modulus);
    bbs_state_d62_t other;
    assert(bbs_init_d62(&other, 1000003ULL, 999983ULL, 43ULL));
    assert(bbs_next_u64_d62(&other) != u1);
    assert(!bbs_init_d62(&st, 1000004ULL, 999983ULL, 42ULL));
    assert(!bbs_init_d62(&st, 1000003ULL, 1000033ULL, 42ULL));
    assert(!bbs_init_d62(&st, 1000003ULL, 1000003ULL, 42ULL));
    assert(!bbs_init_d62(&st, 1000003ULL, 999983ULL, 1ULL));
    assert(!bbs_init_d62(&st, 1000003ULL, 999983ULL, 1000003ULL));
    assert(!bbs_init_d62(NULL, 1000003ULL, 999983ULL, 42ULL));
    assert(bbs_modular_prng_d62_verify_guard(true) == BBS_MODULAR_PRNG_D62_OK);
    return 0;
}
