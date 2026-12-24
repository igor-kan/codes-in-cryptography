#include "interface.h"
#include <math.h>
#include <string.h>

static uint64_t k_rotl(uint64_t x, int n) { return n == 0 ? x : ((x << n) | (x >> (64 - n))); }
void keccak_f1600_d1224(uint64_t a[25]) {
    static const uint64_t RC[24] = {
        0x0000000000000001ULL,0x0000000000008082ULL,0x800000000000808aULL,0x8000000080008000ULL,
        0x000000000000808bULL,0x0000000080000001ULL,0x8000000080008081ULL,0x8000000000008009ULL,
        0x000000000000008aULL,0x0000000000000088ULL,0x0000000080008009ULL,0x000000008000000aULL,
        0x000000008000808bULL,0x800000000000008bULL,0x8000000000008089ULL,0x8000000000008003ULL,
        0x8000000000008002ULL,0x8000000000000080ULL,0x000000000000800aULL,0x800000008000000aULL,
        0x8000000080008081ULL,0x8000000000008080ULL,0x0000000080000001ULL,0x8000000080008008ULL
    };
    static const int RHO[25] = {0,1,62,28,27,36,44,6,55,20,3,10,43,25,39,41,45,15,21,8,18,2,61,56,14};
    static const int PI[25]  = {0,10,20,5,15,16,1,11,21,6,7,17,2,12,22,23,8,18,3,13,14,24,9,19,4};
    for (int r = 0; r < 24; ++r) {
        uint64_t c[5], d[5], b[25];
        for (int x = 0; x < 5; ++x) c[x] = a[x] ^ a[x+5] ^ a[x+10] ^ a[x+15] ^ a[x+20];
        for (int x = 0; x < 5; ++x) d[x] = c[(x+4)%5] ^ k_rotl(c[(x+1)%5], 1);
        for (int i = 0; i < 25; ++i) a[i] ^= d[i % 5];
        for (int i = 0; i < 25; ++i) b[PI[i]] = k_rotl(a[i], RHO[i]);
        for (int y = 0; y < 5; ++y)
            for (int x = 0; x < 5; ++x)
                a[5*y + x] = b[5*y + x] ^ ((~b[5*y + (x+1)%5]) & b[5*y + (x+2)%5]);
        a[0] ^= RC[r];
    }
}
