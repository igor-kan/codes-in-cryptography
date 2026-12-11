#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    uint64_t _pa[2] = {11ULL, 22ULL}, _pb[2] = {33ULL, 44ULL};
    assert(lucas_lehmer_mersenne_d69_parallel_fold_pair(_pa, 2, _pb, 2) != 0ULL);
    const uint32_t known[9] = {2U, 3U, 5U, 7U, 13U, 17U, 19U, 31U, 61U};
    for (uint32_t p = 2U; p <= 63U; ++p) {
        lucas_lehmer_mersenne_d69_t ctx;
        lucas_lehmer_mersenne_d69_err_t rc = lucas_lehmer_mersenne_d69_init(&ctx, p);
        int prime_exp = 1;
        for (uint32_t d = 2U; d * d <= p; ++d) {
            if ((p % d) == 0U) {
                prime_exp = 0;
                break;
            }
        }
        if (prime_exp == 0) {
            assert(rc == LUCAS_LEHMER_MERSENNE_D69_ERR_INVALID);
            continue;
        }
        assert(rc == LUCAS_LEHMER_MERSENNE_D69_OK);
        bool got = false;
        assert(lucas_lehmer_mersenne_d69_test(&ctx, &got) == LUCAS_LEHMER_MERSENNE_D69_OK);
        bool want = false;
        for (size_t i = 0U; i < 9U; ++i) {
            if (known[i] == p) {
                want = true;
                break;
            }
        }
        assert(got == want);
    }
    return 0;
}
