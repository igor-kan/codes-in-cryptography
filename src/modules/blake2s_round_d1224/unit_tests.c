#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(blake2s_round_d1224_validate_len(1) == BLAKE2S_ROUND_D1224_OK);
    const uint8_t msg[3] = {'a','b','c'};
    uint8_t d[32];
    blake2s_256_d1224(msg, 3, d);
    assert(d[0] == 0x50 && d[1] == 0x8c && d[30] == 0x59 && d[31] == 0x82);
    assert(blake2s_round_d1224_verify_guard(true) == BLAKE2S_ROUND_D1224_OK);
    return 0;
}
