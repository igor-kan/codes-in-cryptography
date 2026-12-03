#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    uint64_t _pa[2] = {11ULL, 22ULL}, _pb[2] = {33ULL, 44ULL};
    assert(sm3_hash_d65_parallel_fold_pair(_pa, 2, _pb, 2) != 0ULL);
    for (unsigned t = 0U; t < 8U; ++t) {
        uint8_t msg[80];
        for (size_t i = 0U; i < 80U; ++i) msg[i] = (uint8_t)(t * 13U + i * 7U + 1U);
        uint8_t a[32];
        uint8_t b[32];
        uint8_t c[32];
        sm3_hash_d65(msg, 80U, a);
        sm3_hash_d65(msg, 80U, b);
        assert(memcmp(a, b, 32U) == 0);
        msg[(t * 11U) % 80U] ^= 0x01U;
        sm3_hash_d65(msg, 80U, c);
        assert(memcmp(a, c, 32U) != 0);
    }
    for (size_t len = 0U; len <= 70U; len += 7U) {
        uint8_t msg[70];
        for (size_t i = 0U; i < len; ++i) msg[i] = (uint8_t)(i * 5U + 3U);
        uint8_t one[32];
        uint8_t two[32];
        sm3_hash_d65(msg, len, one);
        sm3_ctx_d65_t ctx;
        sm3_init_d65(&ctx);
        sm3_update_d65(&ctx, msg, len);
        sm3_final_d65(&ctx, two);
        assert(memcmp(one, two, 32U) == 0);
    }
    return 0;
}
