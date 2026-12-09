#include "interface.h"
#include <math.h>
#include <string.h>

static uint64_t dh_mulmod_d68(uint64_t a, uint64_t b, uint64_t m) {
    return (uint64_t)(((__uint128_t)a * (__uint128_t)b) % (__uint128_t)m);
}

static uint64_t dh_powmod_d68(uint64_t base, uint64_t exp, uint64_t mod) {
    uint64_t result = 1U % mod;
    base %= mod;
    while (exp != 0U) {
        if ((exp & 1U) != 0U) result = dh_mulmod_d68(result, base, mod);
        base = dh_mulmod_d68(base, base, mod);
        exp >>= 1;
    }
    return result;
}

static int dh_is_prime_d68(uint64_t n) {
    if (n < 2U) return 0;
    if ((n & 1U) == 0U) return (n == 2U) ? 1 : 0;
    for (uint64_t d = 3U; d * d <= n; d += 2U) {
        if ((n % d) == 0U) return 0;
    }
    return 1;
}

dh_key_exchange_d68_err_t dh_key_exchange_d68_init(dh_key_exchange_d68_params_t* params, uint64_t p, uint64_t g) {
    if (params == NULL) return DH_KEY_EXCHANGE_D68_ERR_NULL;
    if (p < 7U || p > 1000000000ULL) return DH_KEY_EXCHANGE_D68_ERR_BOUNDS;
    if (!dh_is_prime_d68(p)) return DH_KEY_EXCHANGE_D68_ERR_INVALID;
    if (g < 2U || g >= p) return DH_KEY_EXCHANGE_D68_ERR_BOUNDS;
    params->p = p;
    params->g = g;
    return DH_KEY_EXCHANGE_D68_OK;
}

dh_key_exchange_d68_err_t dh_key_exchange_d68_public(const dh_key_exchange_d68_params_t* params, uint64_t priv, uint64_t* pub) {
    if (params == NULL || pub == NULL) return DH_KEY_EXCHANGE_D68_ERR_NULL;
    if (params->p < 7U || params->p > 1000000000ULL) return DH_KEY_EXCHANGE_D68_ERR_INVALID;
    if (priv < 1U || priv >= params->p - 1U) return DH_KEY_EXCHANGE_D68_ERR_BOUNDS;
    *pub = dh_powmod_d68(params->g, priv, params->p);
    return DH_KEY_EXCHANGE_D68_OK;
}

dh_key_exchange_d68_err_t dh_key_exchange_d68_shared(const dh_key_exchange_d68_params_t* params, uint64_t priv, uint64_t peer_pub, uint64_t* secret) {
    if (params == NULL || secret == NULL) return DH_KEY_EXCHANGE_D68_ERR_NULL;
    if (params->p < 7U || params->p > 1000000000ULL) return DH_KEY_EXCHANGE_D68_ERR_INVALID;
    if (priv < 1U || priv >= params->p - 1U) return DH_KEY_EXCHANGE_D68_ERR_BOUNDS;
    if (peer_pub < 2U || peer_pub >= params->p) return DH_KEY_EXCHANGE_D68_ERR_BOUNDS;
    *secret = dh_powmod_d68(peer_pub, priv, params->p);
    return DH_KEY_EXCHANGE_D68_OK;
}
