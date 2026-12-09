#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    uint64_t _pa[2] = {11ULL, 22ULL}, _pb[2] = {33ULL, 44ULL};
    assert(feistel_network_d68_parallel_fold_pair(_pa, 2, _pb, 2) != 0ULL);
    const uint32_t key[8] = {0x11111111U, 0x22222222U, 0x33333333U, 0x44444444U, 0x55555555U, 0x66666666U, 0x77777777U, 0x88888888U};
    feistel_network_d68_t ctx;
    assert(feistel_network_d68_init(&ctx, key, 6U) == FEISTEL_NETWORK_D68_OK);
    uint64_t state = 0x9e3779b97f4a7c15ULL;
    for (uint32_t t = 0U; t < 32U; ++t) {
        state = state * 6364136223846793005ULL + 1442695040888963407ULL;
        uint64_t ct = 0U;
        uint64_t rt = 0U;
        assert(feistel_network_d68_encrypt(&ctx, state, &ct) == FEISTEL_NETWORK_D68_OK);
        assert(feistel_network_d68_decrypt(&ctx, ct, &rt) == FEISTEL_NETWORK_D68_OK);
        assert(rt == state);
    }
    return 0;
}
