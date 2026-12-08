#include "interface.h"
#include <math.h>
#include <string.h>

static uint64_t lwe_regev_next_d67(uint64_t* state) {
    *state = (*state) * 6364136223846793005ULL + 1442695040888963407ULL;
    return *state;
}

lwe_regev_d67_err_t lwe_regev_d67_init(lwe_regev_d67_key_t* key, uint32_t q, uint64_t seed) {
    if (key == NULL) return LWE_REGEV_D67_ERR_NULL;
    if (q < 16U || q > (1U << 20)) return LWE_REGEV_D67_ERR_BOUNDS;
    if ((q & 1U) == 0U) return LWE_REGEV_D67_ERR_INVALID;
    uint64_t st = seed;
    for (uint32_t j = 0U; j < LWE_REGEV_D67_N; ++j) {
        key->s[j] = (uint8_t)((lwe_regev_next_d67(&st) >> 63) & 1U);
    }
    for (uint32_t i = 0U; i < LWE_REGEV_D67_M; ++i) {
        int64_t acc = 0;
        for (uint32_t j = 0U; j < LWE_REGEV_D67_N; ++j) {
            uint32_t av = (uint32_t)(lwe_regev_next_d67(&st) % (uint64_t)q);
            key->a[i][j] = av;
            if (key->s[j] != 0U) acc += (int64_t)av;
        }
        int32_t e = (int32_t)(lwe_regev_next_d67(&st) % 3U) - 1;
        acc += (int64_t)e;
        acc %= (int64_t)q;
        if (acc < 0) acc += (int64_t)q;
        key->b[i] = (uint32_t)acc;
    }
    key->q = q;
    return LWE_REGEV_D67_OK;
}

lwe_regev_d67_err_t lwe_regev_d67_encrypt(const lwe_regev_d67_key_t* key, uint8_t bit, uint64_t rand_seed, uint32_t* out) {
    if (key == NULL || out == NULL) return LWE_REGEV_D67_ERR_NULL;
    if (key->q < 16U) return LWE_REGEV_D67_ERR_INVALID;
    uint64_t st = rand_seed;
    uint32_t u[LWE_REGEV_D67_N];
    for (uint32_t j = 0U; j < LWE_REGEV_D67_N; ++j) u[j] = 0U;
    uint32_t v = 0U;
    for (uint32_t i = 0U; i < LWE_REGEV_D67_M; ++i) {
        uint32_t ri = (uint32_t)((lwe_regev_next_d67(&st) >> 63) & 1U);
        if (ri != 0U) {
            for (uint32_t j = 0U; j < LWE_REGEV_D67_N; ++j) {
                uint32_t t = u[j] + key->a[i][j];
                if (t >= key->q) t -= key->q;
                u[j] = t;
            }
            uint32_t t2 = v + key->b[i];
            if (t2 >= key->q) t2 -= key->q;
            v = t2;
        }
    }
    if ((bit & 1U) != 0U) {
        v += key->q / 2U;
        if (v >= key->q) v -= key->q;
    }
    for (uint32_t j = 0U; j < LWE_REGEV_D67_N; ++j) out[j] = u[j];
    out[LWE_REGEV_D67_N] = v;
    return LWE_REGEV_D67_OK;
}

lwe_regev_d67_err_t lwe_regev_d67_decrypt(const lwe_regev_d67_key_t* key, const uint32_t* in, uint8_t* bit) {
    if (key == NULL || in == NULL || bit == NULL) return LWE_REGEV_D67_ERR_NULL;
    if (key->q < 16U) return LWE_REGEV_D67_ERR_INVALID;
    int64_t d = (int64_t)in[LWE_REGEV_D67_N];
    for (uint32_t j = 0U; j < LWE_REGEV_D67_N; ++j) {
        if (key->s[j] != 0U) d -= (int64_t)in[j];
    }
    d %= (int64_t)key->q;
    if (d < 0) d += (int64_t)key->q;
    uint32_t quarter = key->q / 4U;
    uint32_t three = (3U * key->q) / 4U;
    *bit = (uint8_t)((d >= (int64_t)quarter && d < (int64_t)three) ? 1U : 0U);
    return LWE_REGEV_D67_OK;
}
