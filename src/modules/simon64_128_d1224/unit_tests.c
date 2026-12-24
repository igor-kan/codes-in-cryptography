#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(simon64_128_d1224_validate_len(1) == SIMON64_128_D1224_OK);
    const uint32_t k[4] = {0x03020100U,0x0b0a0908U,0x13121110U,0x1b1a1918U};
    uint32_t rk[44]; simon64_expand_d1224(k, rk);
    uint32_t blk[2] = {0x6c617669U, 0x75716520U};
    simon64_enc_d1224(blk, rk);
    uint32_t c0 = blk[0], c1 = blk[1];
    simon64_dec_d1224(blk, rk);
    assert(c0 != 0x6c617669U && c1 != 0x75716520U);
    assert(blk[0] == 0x6c617669U && blk[1] == 0x75716520U);
    assert(simon64_128_d1224_verify_guard(true) == SIMON64_128_D1224_OK);
    return 0;
}
