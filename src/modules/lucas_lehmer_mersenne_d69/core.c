#include "interface.h"
#include <math.h>
#include <string.h>

static bool ll_is_prime_d69(uint32_t n) {
    if (n < 2U) return false;
    if ((n & 1U) == 0U) return n == 2U;
    for (uint32_t d = 3U; d * d <= n; d += 2U) {
        if ((n % d) == 0U) return false;
    }
    return true;
}

static uint64_t ll_mulmod_d69(uint64_t a, uint64_t b, uint64_t m) {
    return (uint64_t)(((__uint128_t)a * (__uint128_t)b) % (__uint128_t)m);
}

lucas_lehmer_mersenne_d69_err_t lucas_lehmer_mersenne_d69_init(lucas_lehmer_mersenne_d69_t* ctx, uint32_t p) {
    if (ctx == NULL) return LUCAS_LEHMER_MERSENNE_D69_ERR_NULL;
    if (p < 2U || p > LUCAS_LEHMER_MERSENNE_D69_MAX_P) return LUCAS_LEHMER_MERSENNE_D69_ERR_BOUNDS;
    if (!ll_is_prime_d69(p)) return LUCAS_LEHMER_MERSENNE_D69_ERR_INVALID;
    ctx->p = p;
    ctx->mersenne = (((uint64_t)1U << p) - 1U);
    return LUCAS_LEHMER_MERSENNE_D69_OK;
}

lucas_lehmer_mersenne_d69_err_t lucas_lehmer_mersenne_d69_test(const lucas_lehmer_mersenne_d69_t* ctx, bool* is_prime) {
    if (ctx == NULL || is_prime == NULL) return LUCAS_LEHMER_MERSENNE_D69_ERR_NULL;
    if (ctx->p < 2U || ctx->p > LUCAS_LEHMER_MERSENNE_D69_MAX_P) return LUCAS_LEHMER_MERSENNE_D69_ERR_INVALID;
    if (ctx->mersenne != (((uint64_t)1U << ctx->p) - 1U)) return LUCAS_LEHMER_MERSENNE_D69_ERR_INVALID;
    if (ctx->p == 2U) {
        *is_prime = true;
        return LUCAS_LEHMER_MERSENNE_D69_OK;
    }
    uint64_t m = ctx->mersenne;
    uint64_t s = 4U % m;
    for (uint32_t i = 0U; i + 2U < ctx->p; ++i) {
        s = ll_mulmod_d69(s, s, m);
        s = (uint64_t)(((__uint128_t)s + (__uint128_t)m - 2U) % (__uint128_t)m);
    }
    *is_prime = (s == 0U);
    return LUCAS_LEHMER_MERSENNE_D69_OK;
}

uint64_t lucas_lehmer_mersenne_d69_value(const lucas_lehmer_mersenne_d69_t* ctx) {
    if (ctx == NULL) return 0U;
    return ctx->mersenne;
}
