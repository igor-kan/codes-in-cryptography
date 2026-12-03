#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(sm3_hash_d65_validate_len(1) == SM3_HASH_D65_OK);
    sm3_ctx_d65_t ctx;
    uint8_t d1[32];
    uint8_t d2[32];
    uint8_t d3[32];
    const uint8_t expect_abc[32] = {
        0x66U,0xc7U,0xf0U,0xf4U,0x62U,0xeeU,0xedU,0xd9U,
        0xd1U,0xf2U,0xd4U,0x6bU,0xdcU,0x10U,0xe4U,0xe2U,
        0x41U,0x67U,0xc4U,0x87U,0x5cU,0xf2U,0xf7U,0xa2U,
        0x29U,0x7dU,0xa0U,0x2bU,0x8fU,0x4bU,0xa8U,0xe0U
    };
    sm3_hash_d65((const uint8_t*)"abc", 3U, d1);
    assert(memcmp(d1, expect_abc, 32U) == 0);
    sm3_init_d65(&ctx);
    sm3_update_d65(&ctx, (const uint8_t*)"a", 1U);
    sm3_update_d65(&ctx, (const uint8_t*)"bc", 2U);
    sm3_final_d65(&ctx, d2);
    assert(memcmp(d1, d2, 32U) == 0);
    sm3_hash_d65((const uint8_t*)"abc", 3U, d3);
    assert(memcmp(d1, d3, 32U) == 0);
    assert(sm3_hash_d65_verify_guard(true) == SM3_HASH_D65_OK);
    return 0;
}
