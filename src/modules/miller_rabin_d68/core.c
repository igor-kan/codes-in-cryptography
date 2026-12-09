#include "interface.h"
#include <math.h>
#include <string.h>

static uint64_t mr_mulmod_d68(uint64_t a, uint64_t b, uint64_t m) {
    return (uint64_t)(((__uint128_t)a * (__uint128_t)b) % (__uint128_t)m);
}

static uint64_t mr_powmod_d68(uint64_t base, uint64_t exp, uint64_t mod) {
    uint64_t result = 1U % mod;
    base %= mod;
    while (exp != 0U) {
        if ((exp & 1U) != 0U) result = mr_mulmod_d68(result, base, mod);
        base = mr_mulmod_d68(base, base, mod);
        exp >>= 1;
    }
    return result;
}

static int mr_witness_d68(uint64_t a, uint64_t d, uint64_t s, uint64_t n) {
    uint64_t x = mr_powmod_d68(a, d, n);
    if (x == 1U || x == n - 1U) return 0;
    for (uint64_t r = 1U; r < s; ++r) {
        x = mr_mulmod_d68(x, x, n);
        if (x == n - 1U) return 0;
    }
    return 1;
}

miller_rabin_d68_err_t miller_rabin_d68_init(miller_rabin_d68_ctx_t* ctx, uint32_t rounds) {
    static const uint64_t bases[MILLER_RABIN_D68_MAX_BASES] = {
        2ULL, 3ULL, 5ULL, 7ULL, 11ULL, 13ULL, 17ULL, 19ULL, 23ULL, 29ULL, 31ULL, 37ULL
    };
    if (ctx == NULL) return MILLER_RABIN_D68_ERR_NULL;
    if (rounds < 1U) return MILLER_RABIN_D68_ERR_BOUNDS;
    if (rounds > MILLER_RABIN_D68_MAX_BASES) rounds = MILLER_RABIN_D68_MAX_BASES;
    ctx->rounds = rounds;
    for (uint32_t i = 0U; i < MILLER_RABIN_D68_MAX_BASES; ++i) ctx->bases[i] = bases[i];
    return MILLER_RABIN_D68_OK;
}

miller_rabin_d68_err_t miller_rabin_d68_test(const miller_rabin_d68_ctx_t* ctx, uint64_t n, bool* is_prime) {
    if (ctx == NULL || is_prime == NULL) return MILLER_RABIN_D68_ERR_NULL;
    if (ctx->rounds < 1U || ctx->rounds > MILLER_RABIN_D68_MAX_BASES) return MILLER_RABIN_D68_ERR_INVALID;
    *is_prime = false;
    if (n < 2U) return MILLER_RABIN_D68_OK;
    for (uint32_t i = 0U; i < ctx->rounds; ++i) {
        if (n == ctx->bases[i]) {
            *is_prime = true;
            return MILLER_RABIN_D68_OK;
        }
        if ((n % ctx->bases[i]) == 0U) return MILLER_RABIN_D68_OK;
    }
    uint64_t d = n - 1U;
    uint64_t s = 0U;
    while ((d & 1U) == 0U) {
        d >>= 1;
        s += 1U;
    }
    for (uint32_t i = 0U; i < ctx->rounds; ++i) {
        if (mr_witness_d68(ctx->bases[i] % n, d, s, n) != 0) return MILLER_RABIN_D68_OK;
    }
    *is_prime = true;
    return MILLER_RABIN_D68_OK;
}

miller_rabin_d68_err_t miller_rabin_d68_next_prime(const miller_rabin_d68_ctx_t* ctx, uint64_t start, uint64_t* found) {
    if (ctx == NULL || found == NULL) return MILLER_RABIN_D68_ERR_NULL;
    if (start > 0xfffffffffffffff0ULL) return MILLER_RABIN_D68_ERR_BOUNDS;
    uint64_t n = (start < 2U) ? 2U : start;
    if (n > 2U && (n & 1U) == 0U) n += 1U;
    for (uint64_t step = 0U; step < 20000U; ++step) {
        bool prime = false;
        if (miller_rabin_d68_test(ctx, n, &prime) != MILLER_RABIN_D68_OK) return MILLER_RABIN_D68_ERR_INVALID;
        if (prime) {
            *found = n;
            return MILLER_RABIN_D68_OK;
        }
        n = (n == 2U) ? 3U : n + 2U;
    }
    return MILLER_RABIN_D68_ERR_BOUNDS;
}
