#include "interface.h"
#include <math.h>
#include <string.h>

static uint64_t ror64(uint64_t x, int n) { return (x >> n) | (x << (64 - n)); }
void ascon_p12_d1223(uint64_t s[5]) {
    static const uint64_t rc[12] = {0xf0,0xe1,0xd2,0xc3,0xb4,0xa5,0x96,0x87,0x78,0x69,0x5a,0x4b};
    for (int r = 0; r < 12; ++r) {
        s[2] ^= rc[r];
        s[0] ^= s[4]; s[4] ^= s[3]; s[2] ^= s[1];
        uint64_t t0 = ~s[0] & s[1], t1 = ~s[1] & s[2], t2 = ~s[2] & s[3];
        uint64_t t3 = ~s[3] & s[4], t4 = ~s[4] & s[0];
        s[0] ^= t1; s[1] ^= t2; s[2] ^= t3; s[3] ^= t4; s[4] ^= t0;
        s[1] ^= s[0]; s[0] ^= s[4]; s[3] ^= s[2]; s[2] = ~s[2];
        s[0] ^= ror64(s[0], 19) ^ ror64(s[0], 28);
        s[1] ^= ror64(s[1], 61) ^ ror64(s[1], 39);
        s[2] ^= ror64(s[2], 1)  ^ ror64(s[2], 6);
        s[3] ^= ror64(s[3], 10) ^ ror64(s[3], 17);
        s[4] ^= ror64(s[4], 7)  ^ ror64(s[4], 41);
    }
}
