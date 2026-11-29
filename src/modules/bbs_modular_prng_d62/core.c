#include "interface.h"
#include <math.h>
#include <string.h>

static uint64_t bbs_gcd(uint64_t a, uint64_t b) {
    while (b != 0ULL) {
        uint64_t t = a % b;
        a = b;
        b = t;
    }
    return a;
}

static bool bbs_is_prime(uint64_t n) {
    if (n < 2ULL) return false;
    if ((n & 1ULL) == 0ULL) return n == 2ULL;
    for (uint64_t d = 3ULL; d <= n / d; d += 2ULL) {
        if (n % d == 0ULL) return false;
    }
    return true;
}

static uint64_t bbs_square(uint64_t state, uint64_t modulus) {
    return (uint64_t)(((unsigned __int128)state * (unsigned __int128)state) % (unsigned __int128)modulus);
}

bool bbs_init_d62(bbs_state_d62_t* st, uint64_t p, uint64_t q, uint64_t seed) {
    if (st == NULL || p < 3ULL || q < 3ULL || p == q) return false;
    if ((p & 3ULL) != 3ULL || (q & 3ULL) != 3ULL) return false;
    if (!bbs_is_prime(p) || !bbs_is_prime(q)) return false;
    uint64_t n = p * q;
    if (n / p != q) return false;
    if (seed <= 1ULL || seed >= n) return false;
    if (bbs_gcd(seed, n) != 1ULL) return false;
    st->modulus = n;
    st->state = bbs_square(seed, n);
    return true;
}

uint32_t bbs_next_bit_d62(bbs_state_d62_t* st) {
    if (st == NULL || st->modulus == 0ULL) return 0U;
    uint32_t bit = (uint32_t)(st->state & 1ULL);
    st->state = bbs_square(st->state, st->modulus);
    return bit;
}

uint32_t bbs_next_bits_d62(bbs_state_d62_t* st, unsigned count) {
    uint32_t out = 0U;
    unsigned n = count > 32U ? 32U : count;
    for (unsigned i = 0U; i < n; ++i) {
        out |= bbs_next_bit_d62(st) << i;
    }
    return out;
}

uint64_t bbs_next_u64_d62(bbs_state_d62_t* st) {
    uint64_t out = 0ULL;
    for (unsigned i = 0U; i < 64U; ++i) {
        out = (out << 1) | (uint64_t)bbs_next_bit_d62(st);
    }
    return out;
}
