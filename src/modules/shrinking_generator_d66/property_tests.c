#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    uint64_t _pa[2] = {11ULL, 22ULL}, _pb[2] = {33ULL, 44ULL};
    assert(shrinking_generator_d66_parallel_fold_pair(_pa, 2, _pb, 2) != 0ULL);
    uint8_t key[8] = {1U,2U,3U,4U,5U,6U,7U,8U};
    for (size_t len = 1U; len <= 40U; len += 3U) {
        uint8_t src[40];
        uint8_t enc[40];
        uint8_t dec[40];
        for (size_t i = 0U; i < len; ++i) src[i] = (uint8_t)(i * 13U + 5U);
        shrinking_generator_d66_crypt(key, src, enc, len);
        shrinking_generator_d66_crypt(key, enc, dec, len);
        assert(memcmp(src, dec, len) == 0);
    }
    return 0;
}
