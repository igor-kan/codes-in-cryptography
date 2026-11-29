#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    uint64_t _pa[2] = {11ULL, 22ULL}, _pb[2] = {33ULL, 44ULL};
    assert(md4_digest_d62_parallel_fold_pair(_pa, 2, _pb, 2) != 0ULL);
    uint8_t msg[137];
    for (size_t i = 0U; i < sizeof msg; ++i) msg[i] = (uint8_t)(i * 37U + 11U);
    uint8_t one[16];
    md4_digest_d62(msg, sizeof msg, one);
    md4_ctx_d62_t ctx;
    md4_init_d62(&ctx);
    size_t off = 0U;
    while (off < sizeof msg) {
        size_t step = (off * 13U) % 29U + 1U;
        if (step > sizeof msg - off) step = sizeof msg - off;
        md4_update_d62(&ctx, msg + off, step);
        off += step;
    }
    uint8_t many[16];
    md4_final_d62(&ctx, many);
    assert(memcmp(one, many, 16U) == 0);
    uint8_t mutated[137];
    memcpy(mutated, msg, sizeof msg);
    mutated[68] ^= 0x5aU;
    uint8_t two[16];
    md4_digest_d62(mutated, sizeof mutated, two);
    assert(memcmp(one, two, 16U) != 0);
    uint8_t longmsg[71];
    memset(longmsg, 0xa5, sizeof longmsg);
    uint8_t l1[16];
    uint8_t l2[16];
    md4_digest_d62(longmsg, sizeof longmsg, l1);
    md4_ctx_d62_t lc;
    md4_init_d62(&lc);
    for (size_t i = 0U; i < sizeof longmsg; i += 3U) {
        size_t step = 3U;
        if (i + step > sizeof longmsg) step = sizeof longmsg - i;
        md4_update_d62(&lc, longmsg + i, step);
    }
    md4_final_d62(&lc, l2);
    assert(memcmp(l1, l2, 16U) == 0);
    return 0;
}
