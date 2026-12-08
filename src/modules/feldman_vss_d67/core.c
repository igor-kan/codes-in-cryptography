#include "interface.h"
#include <math.h>
#include <string.h>

static uint64_t feldman_vss_mulmod_d67(uint64_t a, uint64_t b, uint64_t m) {
    return (uint64_t)(((__uint128_t)a * (__uint128_t)b) % (__uint128_t)m);
}

static uint64_t feldman_vss_powmod_d67(uint64_t base, uint64_t exp, uint64_t mod) {
    uint64_t result = 1U % mod;
    base %= mod;
    while (exp != 0U) {
        if ((exp & 1U) != 0U) result = feldman_vss_mulmod_d67(result, base, mod);
        base = feldman_vss_mulmod_d67(base, base, mod);
        exp >>= 1;
    }
    return result;
}

static int64_t feldman_vss_modinv_d67(int64_t a, int64_t m) {
    int64_t t = 0;
    int64_t newt = 1;
    int64_t r = m;
    int64_t newr = a % m;
    if (newr < 0) newr += m;
    while (newr != 0) {
        int64_t q = r / newr;
        int64_t tmp = t - q * newt;
        t = newt;
        newt = tmp;
        tmp = r - q * newr;
        r = newr;
        newr = tmp;
    }
    if (r != 1) return -1;
    if (t < 0) t += m;
    return t;
}

static uint64_t feldman_vss_next_d67(uint64_t* state) {
    *state = (*state) * 6364136223846793005ULL + 1442695040888963407ULL;
    return *state;
}

static int feldman_vss_is_prime_d67(uint64_t v) {
    if (v < 2U) return 0;
    for (uint64_t d = 2U; d * d <= v; d += 1U) {
        if ((v % d) == 0U) return 0;
    }
    return 1;
}

feldman_vss_d67_err_t feldman_vss_d67_init(feldman_vss_d67_params_t* params, uint64_t group_p, uint64_t order_q, uint64_t base, uint32_t t, uint32_t n) {
    if (params == NULL) return FELDMAN_VSS_D67_ERR_NULL;
    if (group_p < 5U || group_p > 100000000ULL) return FELDMAN_VSS_D67_ERR_BOUNDS;
    if (order_q < 2U || order_q >= group_p) return FELDMAN_VSS_D67_ERR_BOUNDS;
    if (base < 2U || base >= group_p) return FELDMAN_VSS_D67_ERR_INVALID;
    if (t < 2U || t > FELDMAN_VSS_D67_MAX_T) return FELDMAN_VSS_D67_ERR_BOUNDS;
    if (n < t || n > FELDMAN_VSS_D67_MAX_N) return FELDMAN_VSS_D67_ERR_BOUNDS;
    if (!feldman_vss_is_prime_d67(group_p) || !feldman_vss_is_prime_d67(order_q)) return FELDMAN_VSS_D67_ERR_INVALID;
    if (((group_p - 1U) % order_q) != 0U) return FELDMAN_VSS_D67_ERR_INVALID;
    uint64_t g = feldman_vss_powmod_d67(base, (group_p - 1U) / order_q, group_p);
    if (g == 1U) return FELDMAN_VSS_D67_ERR_INVALID;
    if (feldman_vss_powmod_d67(g, order_q, group_p) != 1U) return FELDMAN_VSS_D67_ERR_INVALID;
    params->group_p = group_p;
    params->order_q = order_q;
    params->g = g;
    params->t = t;
    params->n = n;
    return FELDMAN_VSS_D67_OK;
}

feldman_vss_d67_err_t feldman_vss_d67_split(const feldman_vss_d67_params_t* params, uint32_t secret, uint64_t seed, feldman_vss_d67_shares_t* shares, feldman_vss_d67_comms_t* comms) {
    if (params == NULL || shares == NULL || comms == NULL) return FELDMAN_VSS_D67_ERR_NULL;
    if (params->t < 2U || params->t > FELDMAN_VSS_D67_MAX_T) return FELDMAN_VSS_D67_ERR_INVALID;
    if ((uint64_t)secret >= params->order_q) return FELDMAN_VSS_D67_ERR_BOUNDS;
    uint64_t coeff[FELDMAN_VSS_D67_MAX_T];
    coeff[0] = (uint64_t)secret;
    uint64_t st = seed;
    for (uint32_t j = 1U; j < params->t; ++j) {
        coeff[j] = (feldman_vss_next_d67(&st) % (params->order_q - 1U)) + 1U;
    }
    comms->count = params->t;
    for (uint32_t j = 0U; j < params->t; ++j) {
        comms->c[j] = feldman_vss_powmod_d67(params->g, coeff[j], params->group_p);
    }
    shares->count = params->n;
    for (uint32_t i = 0U; i < params->n; ++i) {
        uint64_t x = (uint64_t)(i + 1U);
        uint64_t val = coeff[params->t - 1U];
        for (int32_t j = (int32_t)params->t - 2; j >= 0; --j) {
            val = feldman_vss_mulmod_d67(val, x, params->order_q);
            val = (val + coeff[(uint32_t)j]) % params->order_q;
        }
        shares->share[i] = (uint32_t)val;
    }
    return FELDMAN_VSS_D67_OK;
}

feldman_vss_d67_err_t feldman_vss_d67_verify_share(const feldman_vss_d67_params_t* params, const feldman_vss_d67_comms_t* comms, uint32_t index, uint32_t share, bool* ok) {
    if (params == NULL || comms == NULL || ok == NULL) return FELDMAN_VSS_D67_ERR_NULL;
    *ok = false;
    if (params->t < 2U || params->t > FELDMAN_VSS_D67_MAX_T) return FELDMAN_VSS_D67_ERR_INVALID;
    if (index < 1U || index > params->n) return FELDMAN_VSS_D67_ERR_BOUNDS;
    if (comms->count != params->t) return FELDMAN_VSS_D67_ERR_INVALID;
    if ((uint64_t)share >= params->order_q) return FELDMAN_VSS_D67_ERR_INVALID;
    uint64_t lhs = feldman_vss_powmod_d67(params->g, (uint64_t)share, params->group_p);
    uint64_t rhs = 1U % params->group_p;
    uint64_t ipow = 1U % params->order_q;
    for (uint32_t j = 0U; j < params->t; ++j) {
        rhs = feldman_vss_mulmod_d67(rhs, feldman_vss_powmod_d67(comms->c[j], ipow, params->group_p), params->group_p);
        ipow = (ipow * (uint64_t)index) % params->order_q;
    }
    *ok = (lhs == rhs);
    return FELDMAN_VSS_D67_OK;
}

feldman_vss_d67_err_t feldman_vss_d67_reconstruct(const feldman_vss_d67_params_t* params, const uint32_t* indices, const uint32_t* values, size_t count, uint32_t* secret) {
    if (params == NULL || indices == NULL || values == NULL || secret == NULL) return FELDMAN_VSS_D67_ERR_NULL;
    if (count < (size_t)params->t || count > (size_t)params->n) return FELDMAN_VSS_D67_ERR_BOUNDS;
    uint64_t q = params->order_q;
    uint64_t acc = 0U;
    for (size_t i = 0U; i < count; ++i) {
        uint64_t xi = (uint64_t)indices[i];
        if (xi < 1U || xi > (uint64_t)params->n) return FELDMAN_VSS_D67_ERR_INVALID;
        for (size_t k = 0U; k < i; ++k) {
            if (indices[k] == indices[i]) return FELDMAN_VSS_D67_ERR_INVALID;
        }
        if ((uint64_t)values[i] >= q) return FELDMAN_VSS_D67_ERR_INVALID;
        uint64_t num = 1U % q;
        uint64_t den = 1U % q;
        for (size_t j = 0U; j < count; ++j) {
            if (j == i) continue;
            uint64_t xj = (uint64_t)indices[j];
            num = feldman_vss_mulmod_d67(num, (q - (xj % q)) % q, q);
            uint64_t diff = (xi >= xj) ? (xi - xj) : (xi + q - xj);
            den = feldman_vss_mulmod_d67(den, diff % q, q);
        }
        int64_t inv = feldman_vss_modinv_d67((int64_t)(den % q), (int64_t)q);
        if (inv < 0) return FELDMAN_VSS_D67_ERR_INVALID;
        uint64_t base = feldman_vss_mulmod_d67(num, (uint64_t)inv, q);
        uint64_t term = feldman_vss_mulmod_d67((uint64_t)values[i], base, q);
        acc = (acc + term) % q;
    }
    *secret = (uint32_t)acc;
    return FELDMAN_VSS_D67_OK;
}
