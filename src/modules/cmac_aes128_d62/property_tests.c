#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    uint64_t _pa[2] = {11ULL, 22ULL}, _pb[2] = {33ULL, 44ULL};
    assert(cmac_aes128_d62_parallel_fold_pair(_pa, 2, _pb, 2) != 0ULL);
    const uint8_t key[16] = {0x00U, 0x11U, 0x22U, 0x33U, 0x44U, 0x55U, 0x66U, 0x77U,
                             0x88U, 0x99U, 0xaaU, 0xbbU, 0xccU, 0xddU, 0xeeU, 0xffU};
    cmac_aes128_ctx_d62_t ctx;
    assert(cmac_aes128_init_d62(&ctx, key));
    for (size_t len = 1U; len <= 48U; ++len) {
        uint8_t msg[48];
        for (size_t i = 0U; i < len; ++i) msg[i] = (uint8_t)(i * 29U + 7U);
        uint8_t t1[16];
        uint8_t t2[16];
        assert(cmac_aes128_d62(&ctx, msg, len, t1));
        assert(cmac_aes128_d62(&ctx, msg, len, t2));
        assert(memcmp(t1, t2, 16U) == 0);
        msg[len / 2U] ^= 0x01U;
        uint8_t t3[16];
        assert(cmac_aes128_d62(&ctx, msg, len, t3));
        assert(memcmp(t1, t3, 16U) != 0);
    }
    uint8_t t4[16];
    uint8_t t5[16];
    uint8_t m0[16] = {0U};
    assert(cmac_aes128_d62(&ctx, m0, 16U, t4));
    assert(cmac_aes128_d62(&ctx, m0, 15U, t5));
    assert(memcmp(t4, t5, 16U) != 0);
    return 0;
}
