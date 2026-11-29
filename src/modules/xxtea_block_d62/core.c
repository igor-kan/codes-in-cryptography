#include "interface.h"
#include <math.h>
#include <string.h>

#define XXTEA_ROUNDS_BASE 6U
#define XXTEA_ROUNDS_SCALE 52U

static uint32_t xxtea_mix(uint32_t z, uint32_t y, uint32_t sum, uint32_t k) {
    uint32_t left = ((z >> 5) ^ (y << 2)) + ((y >> 3) ^ (z << 4));
    uint32_t right = (sum ^ y) + (k ^ z);
    return left ^ right;
}

static void xxtea_encrypt_words(uint32_t* v, size_t n, const uint32_t key[4]) {
    uint32_t rounds = XXTEA_ROUNDS_BASE + XXTEA_ROUNDS_SCALE / (uint32_t)n;
    uint32_t sum = 0U;
    uint32_t z = v[n - 1U];
    do {
        sum += XXTEA_DELTA_D62;
        uint32_t e = (sum >> 2) & 3U;
        for (size_t p = 0U; p + 1U < n; ++p) {
            uint32_t y = v[p + 1U];
            z = v[p] += xxtea_mix(z, y, sum, key[(p & 3U) ^ (size_t)e]);
        }
        uint32_t y = v[0];
        z = v[n - 1U] += xxtea_mix(z, y, sum, key[((n - 1U) & 3U) ^ (size_t)e]);
    } while (--rounds != 0U);
}

static void xxtea_decrypt_words(uint32_t* v, size_t n, const uint32_t key[4]) {
    uint32_t rounds = XXTEA_ROUNDS_BASE + XXTEA_ROUNDS_SCALE / (uint32_t)n;
    uint32_t sum = rounds * XXTEA_DELTA_D62;
    uint32_t y = v[0];
    do {
        uint32_t e = (sum >> 2) & 3U;
        for (size_t p = n - 1U; p > 0U; --p) {
            uint32_t z = v[p - 1U];
            y = v[p] -= xxtea_mix(z, y, sum, key[(p & 3U) ^ (size_t)e]);
        }
        uint32_t z = v[n - 1U];
        y = v[0] -= xxtea_mix(z, y, sum, key[e]);
        sum -= XXTEA_DELTA_D62;
    } while (--rounds != 0U);
}

bool xxtea_encrypt_d62(uint32_t* v, size_t n, const uint32_t key[4]) {
    if (v == NULL || key == NULL || n < 2U) return false;
    xxtea_encrypt_words(v, n, key);
    return true;
}

bool xxtea_decrypt_d62(uint32_t* v, size_t n, const uint32_t key[4]) {
    if (v == NULL || key == NULL || n < 2U) return false;
    xxtea_decrypt_words(v, n, key);
    return true;
}
