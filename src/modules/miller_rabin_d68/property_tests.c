#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    uint64_t _pa[2] = {11ULL, 22ULL}, _pb[2] = {33ULL, 44ULL};
    assert(miller_rabin_d68_parallel_fold_pair(_pa, 2, _pb, 2) != 0ULL);
    miller_rabin_d68_ctx_t ctx;
    assert(miller_rabin_d68_init(&ctx, 12U) == MILLER_RABIN_D68_OK);
    for (uint64_t n = 0U; n <= 300U; ++n) {
        bool got = false;
        assert(miller_rabin_d68_test(&ctx, n, &got) == MILLER_RABIN_D68_OK);
        int want = (n >= 2U) ? 1 : 0;
        if (want != 0) {
            for (uint64_t d = 2U; d * d <= n; ++d) {
                if ((n % d) == 0U) {
                    want = 0;
                    break;
                }
            }
        }
        assert(((got ? 1 : 0) == want));
    }
    return 0;
}
