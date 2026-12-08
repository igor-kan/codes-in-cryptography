#include "interface.h"
#include <math.h>
#include <string.h>

#include "interface.h"
#include <string.h>

static int64_t asmuth_bloom_modinv_d66(int64_t a, int64_t m) {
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

void asmuth_bloom_d66_init(asmuth_bloom_d66_params_t* params) {
    if (params == NULL) return;
    params->moduli[0] = 1009U;
    params->moduli[1] = 1013U;
    params->moduli[2] = 1019U;
    params->moduli[3] = 1021U;
    params->moduli[4] = 1031U;
    params->m0 = ASMUTH_BLOOM_M0_D66;
    params->threshold = ASMUTH_BLOOM_T_D66;
    params->n = ASMUTH_BLOOM_N_D66;
}

asmuth_bloom_d66_err_t asmuth_bloom_d66_split(const asmuth_bloom_d66_params_t* params, uint32_t secret, uint64_t seed, asmuth_bloom_d66_shares_t* shares) {
    if (params == NULL || shares == NULL) return ASMUTH_BLOOM_D66_ERR_NULL;
    if (params->n != ASMUTH_BLOOM_N_D66 || params->threshold != ASMUTH_BLOOM_T_D66) return ASMUTH_BLOOM_D66_ERR_INVALID;
    if (secret >= params->m0) return ASMUTH_BLOOM_D66_ERR_BOUNDS;
    uint64_t m1 = params->moduli[0];
    uint64_t m2 = params->moduli[1];
    uint64_t m3 = params->moduli[2];
    uint64_t msmall = m1 * m2 * m3;
    if (msmall <= (uint64_t)secret) return ASMUTH_BLOOM_D66_ERR_INVALID;
    uint64_t amax = (msmall - 1U - (uint64_t)secret) / (uint64_t)params->m0;
    uint64_t a = seed % (amax + 1U);
    uint64_t y = (uint64_t)secret + a * (uint64_t)params->m0;
    shares->n = params->n;
    for (unsigned i = 0U; i < params->n; ++i) {
        shares->share[i] = (uint32_t)(y % (uint64_t)params->moduli[i]);
    }
    return ASMUTH_BLOOM_D66_OK;
}

asmuth_bloom_d66_err_t asmuth_bloom_d66_reconstruct(const asmuth_bloom_d66_params_t* params, const uint32_t* indices, const uint32_t* values, size_t count, uint32_t* secret_out) {
    if (params == NULL || indices == NULL || values == NULL || secret_out == NULL) return ASMUTH_BLOOM_D66_ERR_NULL;
    if (count < (size_t)params->threshold || count > (size_t)params->n) return ASMUTH_BLOOM_D66_ERR_BOUNDS;
    uint64_t modulus = 1U;
    for (size_t i = 0U; i < count; ++i) {
        uint32_t idx = indices[i];
        if (idx >= params->n) return ASMUTH_BLOOM_D66_ERR_INVALID;
        for (size_t j = 0U; j < i; ++j) {
            if (indices[j] == idx) return ASMUTH_BLOOM_D66_ERR_INVALID;
        }
        modulus *= (uint64_t)params->moduli[idx];
        if (modulus == 0U) return ASMUTH_BLOOM_D66_ERR_OVERFLOW;
    }
    int64_t x = 0;
    for (size_t i = 0U; i < count; ++i) {
        uint32_t idx = indices[i];
        uint64_t mi = (uint64_t)params->moduli[idx];
        uint64_t mi_other = modulus / mi;
        int64_t inv = asmuth_bloom_modinv_d66((int64_t)(mi_other % mi), (int64_t)mi);
        if (inv < 0) return ASMUTH_BLOOM_D66_ERR_INVALID;
        int64_t term = ((int64_t)values[i] * (int64_t)mi_other) % (int64_t)modulus;
        term = (term * inv) % (int64_t)modulus;
        x = (x + term) % (int64_t)modulus;
    }
    if (x < 0) x += (int64_t)modulus;
    *secret_out = (uint32_t)((uint64_t)x % (uint64_t)params->m0);
    return ASMUTH_BLOOM_D66_OK;
}
