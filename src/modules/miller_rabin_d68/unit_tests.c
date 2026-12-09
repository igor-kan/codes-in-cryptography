#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(miller_rabin_d68_validate_len(1) == MILLER_RABIN_D68_OK);
    miller_rabin_d68_ctx_t ctx;
    assert(miller_rabin_d68_init(&ctx, 8U) == MILLER_RABIN_D68_OK);
    assert(ctx.rounds == 8U);
    bool pr = false;
    assert(miller_rabin_d68_test(&ctx, 0ULL, &pr) == MILLER_RABIN_D68_OK);
    assert(!pr);
    assert(miller_rabin_d68_test(&ctx, 2ULL, &pr) == MILLER_RABIN_D68_OK);
    assert(pr);
    assert(miller_rabin_d68_test(&ctx, 4ULL, &pr) == MILLER_RABIN_D68_OK);
    assert(!pr);
    assert(miller_rabin_d68_test(&ctx, 1000003ULL, &pr) == MILLER_RABIN_D68_OK);
    assert(pr);
    assert(miller_rabin_d68_test(&ctx, 1000001ULL, &pr) == MILLER_RABIN_D68_OK);
    assert(!pr);
    uint64_t np = 0U;
    assert(miller_rabin_d68_next_prime(&ctx, 100ULL, &np) == MILLER_RABIN_D68_OK);
    assert(np == 101ULL);
    assert(miller_rabin_d68_next_prime(&ctx, 1000ULL, &np) == MILLER_RABIN_D68_OK);
    assert(np == 1009ULL);
    assert(miller_rabin_d68_verify_guard(true) == MILLER_RABIN_D68_OK);
    return 0;
}
