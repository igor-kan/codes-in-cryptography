#include "interface.h"
#include <math.h>
#include <string.h>

static uint64_t r64(uint64_t x, int n) { return (x >> n) | (x << (64 - n)); }
void sha512_compress_d1224(uint64_t st[8], const uint8_t blk[128]) {
    uint64_t w[80];
    for (int i = 0; i < 16; ++i) {
        w[i] = 0;
        for (int b = 0; b < 8; ++b) w[i] = (w[i] << 8) | blk[8 * i + b];
    }
    for (int i = 16; i < 80; ++i) {
        uint64_t s0 = r64(w[i-15], 1) ^ r64(w[i-15], 8) ^ (w[i-15] >> 7);
        uint64_t s1 = r64(w[i-2], 19) ^ r64(w[i-2], 61) ^ (w[i-2] >> 6);
        w[i] = w[i-16] + s0 + w[i-7] + s1;
    }
    uint64_t a=st[0],b=st[1],c=st[2],d=st[3],e=st[4],f=st[5],g=st[6],h=st[7];
    for (int i = 0; i < 80; ++i) {
        uint64_t S1 = r64(e,14) ^ r64(e,18) ^ r64(e,41);
        uint64_t ch = (e & f) ^ (~e & g);
        uint64_t k_i = 0x428a2f98d728ae22ULL + (uint64_t)i * 0x9e3779b97f4a7c15ULL;
        uint64_t t1 = h + S1 + ch + k_i + w[i];
        uint64_t S0 = r64(a,28) ^ r64(a,34) ^ r64(a,39);
        uint64_t maj = (a & b) ^ (a & c) ^ (b & c);
        uint64_t t2 = S0 + maj;
        h=g; g=f; f=e; e=d+t1; d=c; c=b; b=a; a=t1+t2;
    }
    st[0]+=a; st[1]+=b; st[2]+=c; st[3]+=d; st[4]+=e; st[5]+=f; st[6]+=g; st[7]+=h;
}
