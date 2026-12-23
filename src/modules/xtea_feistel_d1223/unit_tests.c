#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(xtea_feistel_d1223_validate_len(1) == XTEA_FEISTEL_D1223_OK);
    uint32_t k[4] = {0x01234567U, 0x89abcdefU, 0xfedcba98U, 0x76543210U};
    uint32_t v[2] = {0xdeadbeefU, 0xcafebabeU};
    xtea_enc_d1223(v, k);
    assert(v[0] != 0xdeadbeefU);
    xtea_dec_d1223(v, k);
    assert(v[0] == 0xdeadbeefU && v[1] == 0xcafebabeU);
    assert(xtea_feistel_d1223_verify_guard(true) == XTEA_FEISTEL_D1223_OK);
    return 0;
}
