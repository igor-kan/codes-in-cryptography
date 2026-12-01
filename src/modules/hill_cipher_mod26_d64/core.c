#include "interface.h"
#include <math.h>
#include <string.h>

#include "interface.h"
#include <string.h>

static int32_t hill_mod26_d64(int32_t x) {
    int32_t r = x % 26;
    if (r < 0) r += 26;
    return r;
}

static int32_t hill_gcd26_d64(int32_t a) {
    int32_t b = 26;
    a = hill_mod26_d64(a);
    while (b != 0) {
        int32_t t = a % b;
        a = b;
        b = t;
    }
    return a;
}

static int32_t hill_inv_mod26_d64(int32_t a) {
    a = hill_mod26_d64(a);
    for (int32_t x = 1; x < 26; ++x) {
        if (hill_mod26_d64(a * x) == 1) return x;
    }
    return -1;
}

static int32_t hill_det3_d64(const int32_t m[HILL_DIM_D64][HILL_DIM_D64]) {
    int32_t d0 = m[1][1] * m[2][2] - m[1][2] * m[2][1];
    int32_t d1 = m[1][0] * m[2][2] - m[1][2] * m[2][0];
    int32_t d2 = m[1][0] * m[2][1] - m[1][1] * m[2][0];
    return m[0][0] * d0 - m[0][1] * d1 + m[0][2] * d2;
}

hill_cipher_mod26_d64_err_t hill_set_key_d64(hill_key_d64_t* key, const int32_t values[9]) {
    if (key == NULL || values == NULL) return HILL_CIPHER_MOD26_D64_ERR_NULL;
    for (unsigned r = 0U; r < 3U; ++r) {
        for (unsigned c = 0U; c < 3U; ++c) key->mat[r][c] = hill_mod26_d64(values[3U * r + c]);
    }
    int32_t det = hill_det3_d64(key->mat);
    if (hill_gcd26_d64(det) != 1) {
        key->ready = false;
        return HILL_CIPHER_MOD26_D64_ERR_INVALID;
    }
    int32_t det_inv = hill_inv_mod26_d64(det);
    if (det_inv < 0) {
        key->ready = false;
        return HILL_CIPHER_MOD26_D64_ERR_INVALID;
    }
    int32_t cof[3][3];
    cof[0][0] = key->mat[1][1] * key->mat[2][2] - key->mat[1][2] * key->mat[2][1];
    cof[0][1] = -(key->mat[1][0] * key->mat[2][2] - key->mat[1][2] * key->mat[2][0]);
    cof[0][2] = key->mat[1][0] * key->mat[2][1] - key->mat[1][1] * key->mat[2][0];
    cof[1][0] = -(key->mat[0][1] * key->mat[2][2] - key->mat[0][2] * key->mat[2][1]);
    cof[1][1] = key->mat[0][0] * key->mat[2][2] - key->mat[0][2] * key->mat[2][0];
    cof[1][2] = -(key->mat[0][0] * key->mat[2][1] - key->mat[0][1] * key->mat[2][0]);
    cof[2][0] = key->mat[0][1] * key->mat[1][2] - key->mat[0][2] * key->mat[1][1];
    cof[2][1] = -(key->mat[0][0] * key->mat[1][2] - key->mat[0][2] * key->mat[1][0]);
    cof[2][2] = key->mat[0][0] * key->mat[1][1] - key->mat[0][1] * key->mat[1][0];
    for (unsigned r = 0U; r < 3U; ++r) {
        for (unsigned c = 0U; c < 3U; ++c) key->inv[r][c] = hill_mod26_d64(det_inv * cof[c][r]);
    }
    key->ready = true;
    return HILL_CIPHER_MOD26_D64_OK;
}

static uint8_t hill_letter_d64(uint8_t ch) {
    if (ch < 'A' || ch > 'Z') return 0U;
    return (uint8_t)(ch - 'A');
}

void hill_encrypt_block_d64(const hill_key_d64_t* key, const uint8_t* in, uint8_t* out, size_t len) {
    if (key == NULL || in == NULL || out == NULL || !key->ready) return;
    for (size_t b = 0U; b + 3U <= len; b += 3U) {
        int32_t v[3];
        for (unsigned i = 0U; i < 3U; ++i) v[i] = (int32_t)hill_letter_d64(in[b + i]);
        for (unsigned r = 0U; r < 3U; ++r) {
            int32_t acc = 0;
            for (unsigned c = 0U; c < 3U; ++c) acc += key->mat[r][c] * v[c];
            out[b + r] = (uint8_t)('A' + hill_mod26_d64(acc));
        }
    }
}

void hill_decrypt_block_d64(const hill_key_d64_t* key, const uint8_t* in, uint8_t* out, size_t len) {
    if (key == NULL || in == NULL || out == NULL || !key->ready) return;
    for (size_t b = 0U; b + 3U <= len; b += 3U) {
        int32_t v[3];
        for (unsigned i = 0U; i < 3U; ++i) v[i] = (int32_t)hill_letter_d64(in[b + i]);
        for (unsigned r = 0U; r < 3U; ++r) {
            int32_t acc = 0;
            for (unsigned c = 0U; c < 3U; ++c) acc += key->inv[r][c] * v[c];
            out[b + r] = (uint8_t)('A' + hill_mod26_d64(acc));
        }
    }
}
