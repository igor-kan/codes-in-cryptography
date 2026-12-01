#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    uint64_t _pa[2] = {11ULL, 22ULL}, _pb[2] = {33ULL, 44ULL};
    assert(groestl256_hash_d64_parallel_fold_pair(_pa, 2, _pb, 2) != 0ULL);
    for (unsigned t = 0U; t < 8U; ++t) {
        uint8_t msg[40];
        for (size_t i = 0U; i < 40U; ++i) msg[i] = (uint8_t)(t * 13U + i * 7U + 1U);
        uint8_t a[32];
        uint8_t b[32];
        groestl256_hash_d64(msg, 40U, a);
        groestl256_hash_d64(msg, 40U, b);
        assert(memcmp(a, b, 32U) == 0);
        msg[t % 40U] ^= 0x01U;
        uint8_t c[32];
        groestl256_hash_d64(msg, 40U, c);
        assert(memcmp(a, c, 32U) != 0);
    }
    for (size_t len = 55U; len <= 66U; ++len) {
        uint8_t msg[66];
        for (size_t i = 0U; i < len; ++i) msg[i] = (uint8_t)(i * 5U + 3U);
        uint8_t one[32];
        uint8_t two[32];
        groestl256_hash_d64(msg, len, one);
        groestl256_ctx_d64_t ctx;
        groestl256_init_d64(&ctx);
        groestl256_update_d64(&ctx, msg, len);
        groestl256_final_d64(&ctx, two);
        assert(memcmp(one, two, 32U) == 0);
    }
    return 0;
}
