#include "interface.h"
#include <math.h>
#include <string.h>

static uint64_t arx_prf(uint64_t k, uint64_t m) {
    uint64_t z = k ^ (m * 0x9e3779b97f4a7c15ULL);
    z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL;
    z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL;
    return z ^ (z >> 31);
}
kdf_prk_t kdf_extract_d1223(uint64_t salt, const uint8_t* ikm, size_t n) {
    uint64_t a = salt ^ 0x243f6a8885a308d3ULL, b = salt ^ 0x13198a2e03707344ULL;
    for (size_t i = 0; i < n; ++i) { a = arx_prf(a, ikm[i] + i * 257ULL); b = arx_prf(b ^ a, ikm[i]); }
    return (kdf_prk_t){a, b};
}
void kdf_expand_d1223(kdf_prk_t prk, const uint8_t* info, size_t info_len, uint8_t* okm, size_t out_len) {
    uint64_t prev = 0ULL;
    size_t w = 0, ctr = 1;
    while (w < out_len) {
        uint64_t h = arx_prf(prk.lo, prev ^ (uint64_t)ctr);
        for (size_t i = 0; i < info_len; ++i) h = arx_prf(h ^ prk.hi, info[i] + i);
        prev = h;
        for (int b = 0; b < 8 && w < out_len; ++b) okm[w++] = (uint8_t)(h >> (8 * b));
        ++ctr;
    }
}
