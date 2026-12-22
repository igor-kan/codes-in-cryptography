#include "interface.h"
#include <math.h>
#include <string.h>

static int mysz_letter_d72(char c) {
    if (c >= 'A' && c <= 'Z') return (int)(c - 'A');
    if (c >= 'a' && c <= 'z') return (int)(c - 'a');
    return -1;
}

myszkowski_transposition_d72_err_t myszkowski_transposition_d72_init(myszkowski_transposition_d72_t* cipher, const char* key, size_t klen) {
    if (cipher == NULL || key == NULL) return MYSZKOWSKI_TRANSPOSITION_D72_ERR_NULL;
    cipher->ready = 0U;
    if (klen < 1U || klen > MYSZKOWSKI_TRANSPOSITION_D72_MAX_KEY) return MYSZKOWSKI_TRANSPOSITION_D72_ERR_BOUNDS;
    uint8_t vals[MYSZKOWSKI_TRANSPOSITION_D72_MAX_KEY];
    for (size_t i = 0U; i < klen; ++i) {
        int v = mysz_letter_d72(key[i]);
        if (v < 0) return MYSZKOWSKI_TRANSPOSITION_D72_ERR_INVALID;
        vals[i] = (uint8_t)v;
    }
    uint8_t levels = 0U;
    for (size_t j = 0U; j < klen; ++j) {
        uint8_t r = 0U;
        for (int v = 0; v < (int)vals[j]; ++v) {
            bool present = false;
            for (size_t k = 0U; k < klen; ++k) {
                if (vals[k] == (uint8_t)v) { present = true; break; }
            }
            if (present) r += 1U;
        }
        cipher->rank[j] = r;
        if ((uint8_t)(r + 1U) > levels) levels = (uint8_t)(r + 1U);
    }
    cipher->klen = klen;
    cipher->levels = levels;
    cipher->ready = 1U;
    return MYSZKOWSKI_TRANSPOSITION_D72_OK;
}

myszkowski_transposition_d72_err_t myszkowski_transposition_d72_encrypt(const myszkowski_transposition_d72_t* cipher, const char* in, size_t len, char* out) {
    if (cipher == NULL || out == NULL) return MYSZKOWSKI_TRANSPOSITION_D72_ERR_NULL;
    if (in == NULL && len != 0U) return MYSZKOWSKI_TRANSPOSITION_D72_ERR_NULL;
    if (cipher->ready != 1U) return MYSZKOWSKI_TRANSPOSITION_D72_ERR_INVALID;
    if (len > MYSZKOWSKI_TRANSPOSITION_D72_MAX_TEXT) return MYSZKOWSKI_TRANSPOSITION_D72_ERR_BOUNDS;
    char src[MYSZKOWSKI_TRANSPOSITION_D72_MAX_TEXT];
    for (size_t i = 0U; i < len; ++i) {
        int v = mysz_letter_d72(in[i]);
        if (v < 0) return MYSZKOWSKI_TRANSPOSITION_D72_ERR_INVALID;
        src[i] = (char)('A' + v);
    }
    size_t rows = (len + cipher->klen - 1U) / cipher->klen;
    size_t p = 0U;
    for (size_t lv = 0U; lv < (size_t)cipher->levels; ++lv) {
        for (size_t row = 0U; row < rows; ++row) {
            for (size_t col = 0U; col < cipher->klen; ++col) {
                if ((size_t)cipher->rank[col] == lv) {
                    size_t idx = row * cipher->klen + col;
                    if (idx < len) out[p++] = src[idx];
                }
            }
        }
    }
    if (p != len) return MYSZKOWSKI_TRANSPOSITION_D72_ERR_INVARIANT;
    return MYSZKOWSKI_TRANSPOSITION_D72_OK;
}

myszkowski_transposition_d72_err_t myszkowski_transposition_d72_decrypt(const myszkowski_transposition_d72_t* cipher, const char* in, size_t len, char* out) {
    if (cipher == NULL || out == NULL) return MYSZKOWSKI_TRANSPOSITION_D72_ERR_NULL;
    if (in == NULL && len != 0U) return MYSZKOWSKI_TRANSPOSITION_D72_ERR_NULL;
    if (cipher->ready != 1U) return MYSZKOWSKI_TRANSPOSITION_D72_ERR_INVALID;
    if (len > MYSZKOWSKI_TRANSPOSITION_D72_MAX_TEXT) return MYSZKOWSKI_TRANSPOSITION_D72_ERR_BOUNDS;
    char src[MYSZKOWSKI_TRANSPOSITION_D72_MAX_TEXT];
    for (size_t i = 0U; i < len; ++i) {
        int v = mysz_letter_d72(in[i]);
        if (v < 0) return MYSZKOWSKI_TRANSPOSITION_D72_ERR_INVALID;
        src[i] = (char)('A' + v);
    }
    size_t rows = (len + cipher->klen - 1U) / cipher->klen;
    size_t p = 0U;
    for (size_t lv = 0U; lv < (size_t)cipher->levels; ++lv) {
        for (size_t row = 0U; row < rows; ++row) {
            for (size_t col = 0U; col < cipher->klen; ++col) {
                if ((size_t)cipher->rank[col] == lv) {
                    size_t idx = row * cipher->klen + col;
                    if (idx < len) {
                        if (p >= len) return MYSZKOWSKI_TRANSPOSITION_D72_ERR_INVARIANT;
                        out[idx] = src[p++];
                    }
                }
            }
        }
    }
    if (p != len) return MYSZKOWSKI_TRANSPOSITION_D72_ERR_INVARIANT;
    return MYSZKOWSKI_TRANSPOSITION_D72_OK;
}
