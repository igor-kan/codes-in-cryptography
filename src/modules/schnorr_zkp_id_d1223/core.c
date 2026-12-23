#include "interface.h"
#include <math.h>
#include <string.h>

uint64_t zkp_pow_d1223(uint64_t base, uint64_t exp) {
    uint64_t res = 1ULL; base %= ZKP_P;
    while (exp > 0ULL) {
        if (exp & 1ULL) res = (uint64_t)(((__uint128_t)res * base) % ZKP_P);
        base = (uint64_t)(((__uint128_t)base * base) % ZKP_P);
        exp >>= 1;
    }
    return res;
}
static uint64_t fs_hash(uint64_t R, uint64_t y, uint64_t msg) {
    uint64_t z = R ^ (y * 0x9e3779b97f4a7c15ULL) ^ (msg * 0xbf58476d1ce4e5b9ULL);
    z = (z ^ (z >> 30)) * 0x94d049bb133111ebULL;
    return (z ^ (z >> 31)) % ZKP_Q;
}
schnorr_pf_t zkp_prove_d1223(uint64_t x, uint64_t k, uint64_t y, uint64_t msg) {
    uint64_t R = zkp_pow_d1223(ZKP_G, k % ZKP_Q);
    uint64_t c = fs_hash(R, y, msg);
    uint64_t s = (k % ZKP_Q + (uint64_t)(((__uint128_t)c * (x % ZKP_Q)) % ZKP_Q)) % ZKP_Q;
    return (schnorr_pf_t){R, s};
}
bool zkp_verify_d1223(uint64_t y, uint64_t msg, schnorr_pf_t pf) {
    uint64_t c = fs_hash(pf.R, y, msg);
    uint64_t lhs = zkp_pow_d1223(ZKP_G, pf.s);
    uint64_t rhs = (uint64_t)(((__uint128_t)pf.R * zkp_pow_d1223(y, c)) % ZKP_P);
    return lhs == rhs;
}
