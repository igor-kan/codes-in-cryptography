#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(speck64_128_d1223_validate_len(1) == SPECK64_128_D1223_OK);
    const uint32_t k[4] = {0x03020100U, 0x0b0a0908U, 0x13121110U, 0x1b1a1918U};
    uint32_t rk[27]; speck64_expand_d1223(k, rk);
    uint32_t blk[2] = {0x7475432dU, 0x3b726574U};
    speck64_enc_d1223(blk, rk);
    assert(blk[0] == 0x454e028bU && blk[1] == 0x8c6fa548U);
    speck64_dec_d1223(blk, rk);
    assert(blk[0] == 0x7475432dU && blk[1] == 0x3b726574U);
    assert(speck64_128_d1223_verify_guard(true) == SPECK64_128_D1223_OK);
    return 0;
}
