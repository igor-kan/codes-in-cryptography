#include "interface.h"
#include <math.h>
#include <string.h>

static uint32_t r32(uint32_t x, int n) { return (x >> n) | (x << (32 - n)); }
static const uint32_t HK[64] = {
    0x428a2f98U,0x71374491U,0xb5c0fbcfU,0xe9b5dba5U,0x3956c25bU,0x59f111f1U,0x923f82a4U,0xab1c5ed5U,
    0xd807aa98U,0x12835b01U,0x243185beU,0x550c7dc3U,0x72be5d74U,0x80deb1feU,0x9bdc06a7U,0xc19bf174U,
    0xe49b69c1U,0xefbe4786U,0x0fc19dc6U,0x240ca1ccU,0x2de92c6fU,0x4a7484aaU,0x5cb0a9dcU,0x76f988daU,
    0x983e5152U,0xa831c66dU,0xb00327c8U,0xbf597fc7U,0xc6e00bf3U,0xd5a79147U,0x06ca6351U,0x14292967U,
    0x27b70a85U,0x2e1b2138U,0x4d2c6dfcU,0x53380d13U,0x650a7354U,0x766a0abbU,0x81c2c92eU,0x92722c85U,
    0xa2bfe8a1U,0xa81a664bU,0xc24b8b70U,0xc76c51a3U,0xd192e819U,0xd6990624U,0xf40e3585U,0x106aa070U,
    0x19a4c116U,0x1e376c08U,0x2748774cU,0x34b0bcb5U,0x391c0cb3U,0x4ed8aa4aU,0x5b9cca4fU,0x682e6ff3U,
    0x748f82eeU,0x78a5636fU,0x84c87814U,0x8cc70208U,0x90befffaU,0xa4506cebU,0xbef9a3f7U,0xc67178f2U
};
static void hcomp(uint32_t st[8], const uint8_t blk[64]) {
    uint32_t w[64];
    for (int i = 0; i < 16; ++i)
        w[i] = ((uint32_t)blk[4*i]<<24)|((uint32_t)blk[4*i+1]<<16)|((uint32_t)blk[4*i+2]<<8)|blk[4*i+3];
    for (int i = 16; i < 64; ++i) {
        w[i] = w[i-16] + (r32(w[i-15],7)^r32(w[i-15],18)^(w[i-15]>>3)) + w[i-7] + (r32(w[i-2],17)^r32(w[i-2],19)^(w[i-2]>>10));
    }
    uint32_t a=st[0],b=st[1],c=st[2],d=st[3],e=st[4],f=st[5],g=st[6],h=st[7];
    for (int i = 0; i < 64; ++i) {
        uint32_t t1 = h + (r32(e,6)^r32(e,11)^r32(e,25)) + ((e&f)^(~e&g)) + HK[i] + w[i];
        uint32_t t2 = (r32(a,2)^r32(a,13)^r32(a,22)) + ((a&b)^(a&c)^(b&c));
        h=g; g=f; f=e; e=d+t1; d=c; c=b; b=a; a=t1+t2;
    }
    st[0]+=a; st[1]+=b; st[2]+=c; st[3]+=d; st[4]+=e; st[5]+=f; st[6]+=g; st[7]+=h;
}
static void sha2_2(const uint8_t* p1, size_t n1, const uint8_t* p2, size_t n2, uint8_t out[32]) {
    uint32_t st[8] = {0x6a09e667U,0xbb67ae85U,0x3c6ef372U,0xa54ff53aU,
                      0x510e527fU,0x9b05688cU,0x1f83d9abU,0x5be0cd19U};
    uint8_t blk[64]; size_t bl = 0;
    for (size_t i = 0; i < n1; ++i) { blk[bl++] = p1[i]; if (bl == 64) { hcomp(st, blk); bl = 0; } }
    for (size_t i = 0; i < n2; ++i) { blk[bl++] = p2[i]; if (bl == 64) { hcomp(st, blk); bl = 0; } }
    blk[bl++] = 0x80U;
    if (bl > 56) { while (bl < 64) blk[bl++] = 0; hcomp(st, blk); bl = 0; }
    while (bl < 56) blk[bl++] = 0;
    uint64_t bits = (uint64_t)(n1 + n2) * 8ULL;
    for (int i = 0; i < 8; ++i) blk[56 + i] = (uint8_t)(bits >> (56 - 8 * i));
    hcomp(st, blk);
    for (int i = 0; i < 8; ++i) {
        out[4*i]=(uint8_t)(st[i]>>24); out[4*i+1]=(uint8_t)(st[i]>>16);
        out[4*i+2]=(uint8_t)(st[i]>>8); out[4*i+3]=(uint8_t)st[i];
    }
}
void hmac_sha256_d1223(const uint8_t* key, size_t klen, const uint8_t* msg, size_t mlen, uint8_t out[32]) {
    uint8_t kb[64], ipad[64], opad[64], inner[32];
    memset(kb, 0, sizeof(kb));
    if (klen > 64) sha2_2(key, klen, NULL, 0, kb);
    else memcpy(kb, key, klen);
    for (int i = 0; i < 64; ++i) { ipad[i] = kb[i] ^ 0x36U; opad[i] = kb[i] ^ 0x5cU; }
    sha2_2(ipad, 64, msg, mlen, inner);
    sha2_2(opad, 64, inner, 32, out);
}
