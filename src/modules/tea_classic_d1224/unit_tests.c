#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(tea_classic_d1224_validate_len(1) == TEA_CLASSIC_D1224_OK);
    const uint32_t k[4] = {10,20,30,40}; uint32_t v[2] = {0x12345678U, 0x9abcdef0U};
    tea_enc_d1224(v, k); assert(v[0] != 0x12345678U);
    tea_dec_d1224(v, k); assert(v[0] == 0x12345678U && v[1] == 0x9abcdef0U);
    assert(tea_classic_d1224_verify_guard(true) == TEA_CLASSIC_D1224_OK);
    return 0;
}
