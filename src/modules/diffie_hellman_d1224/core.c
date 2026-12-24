#include "interface.h"
#include <math.h>
#include <string.h>

uint64_t dh_pow_d1224(uint64_t base, uint64_t exp) {
    uint64_t res = 1ULL; base %= DH_P;
    while (exp > 0ULL) {
        if (exp & 1ULL) res = (uint64_t)(((__uint128_t)res * base) % DH_P);
        base = (uint64_t)(((__uint128_t)base * base) % DH_P);
        exp >>= 1;
    }
    return res;
}
dh_pair_t dh_keygen_d1224(uint64_t priv) { return (dh_pair_t){priv, dh_pow_d1224(DH_G, priv)}; }
uint64_t dh_shared_d1224(uint64_t peer_pub, uint64_t priv) { return dh_pow_d1224(peer_pub, priv); }
