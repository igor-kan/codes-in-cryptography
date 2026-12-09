#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    uint64_t _pa[2] = {11ULL, 22ULL}, _pb[2] = {33ULL, 44ULL};
    assert(rail_fence_d68_parallel_fold_pair(_pa, 2, _pb, 2) != 0ULL);
    const char alpha[27] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    for (size_t rails = 2U; rails <= 7U; ++rails) {
        rail_fence_d68_t cipher;
        assert(rail_fence_d68_init(&cipher, rails) == RAIL_FENCE_D68_OK);
        for (size_t len = 1U; len <= 40U; len += 9U) {
            char src[48];
            char enc[48];
            char dec[48];
            for (size_t i = 0U; i < len; ++i) src[i] = alpha[(i * 5U + rails) % 26U];
            assert(rail_fence_d68_encrypt(&cipher, src, len, enc) == RAIL_FENCE_D68_OK);
            assert(rail_fence_d68_decrypt(&cipher, enc, len, dec) == RAIL_FENCE_D68_OK);
            assert(memcmp(src, dec, len) == 0);
        }
    }
    return 0;
}
