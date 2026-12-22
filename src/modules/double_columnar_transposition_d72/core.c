#include "interface.h"
#include <math.h>
#include <string.h>

static int dct_letter_d72(char c) {
    if (c >= 'A' && c <= 'Z') return (int)(c - 'A');
    if (c >= 'a' && c <= 'z') return (int)(c - 'a');
    return -1;
}

static double_columnar_transposition_d72_err_t dct_build_d72(uint8_t* order, const char* key, size_t klen) {
    uint8_t vals[DOUBLE_COLUMNAR_TRANSPOSITION_D72_MAX_KEY];
    for (size_t i = 0U; i < klen; ++i) {
        int v = dct_letter_d72(key[i]);
        if (v < 0) return DOUBLE_COLUMNAR_TRANSPOSITION_D72_ERR_INVALID;
        vals[i] = (uint8_t)v;
        order[i] = (uint8_t)i;
    }
    for (size_t a = 1U; a < klen; ++a) {
        uint8_t tmp = order[a];
        uint8_t tv = vals[tmp];
        size_t b = a;
        while (b > 0U && vals[order[b - 1U]] > tv) {
            order[b] = order[b - 1U];
            b -= 1U;
        }
        order[b] = tmp;
    }
    return DOUBLE_COLUMNAR_TRANSPOSITION_D72_OK;
}

static void dct_col_encrypt_d72(const char* in, size_t len, size_t klen, const uint8_t* order, char* out) {
    size_t p = 0U;
    for (size_t oi = 0U; oi < klen; ++oi) {
        size_t col = (size_t)order[oi];
        for (size_t idx = col; idx < len; idx += klen) out[p++] = in[idx];
    }
}

static void dct_col_decrypt_d72(const char* in, size_t len, size_t klen, const uint8_t* order, char* out) {
    size_t p = 0U;
    for (size_t oi = 0U; oi < klen; ++oi) {
        size_t col = (size_t)order[oi];
        for (size_t idx = col; idx < len; idx += klen) out[idx] = in[p++];
    }
}

double_columnar_transposition_d72_err_t double_columnar_transposition_d72_init(double_columnar_transposition_d72_t* cipher, const char* key1, size_t klen1, const char* key2, size_t klen2) {
    if (cipher == NULL || key1 == NULL || key2 == NULL) return DOUBLE_COLUMNAR_TRANSPOSITION_D72_ERR_NULL;
    cipher->ready = 0U;
    if (klen1 < 1U || klen1 > DOUBLE_COLUMNAR_TRANSPOSITION_D72_MAX_KEY) return DOUBLE_COLUMNAR_TRANSPOSITION_D72_ERR_BOUNDS;
    if (klen2 < 1U || klen2 > DOUBLE_COLUMNAR_TRANSPOSITION_D72_MAX_KEY) return DOUBLE_COLUMNAR_TRANSPOSITION_D72_ERR_BOUNDS;
    double_columnar_transposition_d72_err_t e1 = dct_build_d72(cipher->order1, key1, klen1);
    if (e1 != DOUBLE_COLUMNAR_TRANSPOSITION_D72_OK) return e1;
    double_columnar_transposition_d72_err_t e2 = dct_build_d72(cipher->order2, key2, klen2);
    if (e2 != DOUBLE_COLUMNAR_TRANSPOSITION_D72_OK) return e2;
    cipher->klen1 = klen1;
    cipher->klen2 = klen2;
    cipher->ready = 1U;
    return DOUBLE_COLUMNAR_TRANSPOSITION_D72_OK;
}

double_columnar_transposition_d72_err_t double_columnar_transposition_d72_encrypt(const double_columnar_transposition_d72_t* cipher, const char* in, size_t len, char* out) {
    if (cipher == NULL || out == NULL) return DOUBLE_COLUMNAR_TRANSPOSITION_D72_ERR_NULL;
    if (in == NULL && len != 0U) return DOUBLE_COLUMNAR_TRANSPOSITION_D72_ERR_NULL;
    if (cipher->ready != 1U) return DOUBLE_COLUMNAR_TRANSPOSITION_D72_ERR_INVALID;
    if (len > DOUBLE_COLUMNAR_TRANSPOSITION_D72_MAX_TEXT) return DOUBLE_COLUMNAR_TRANSPOSITION_D72_ERR_BOUNDS;
    char src[DOUBLE_COLUMNAR_TRANSPOSITION_D72_MAX_TEXT];
    for (size_t i = 0U; i < len; ++i) {
        int v = dct_letter_d72(in[i]);
        if (v < 0) return DOUBLE_COLUMNAR_TRANSPOSITION_D72_ERR_INVALID;
        src[i] = (char)('A' + v);
    }
    char mid[DOUBLE_COLUMNAR_TRANSPOSITION_D72_MAX_TEXT];
    dct_col_encrypt_d72(src, len, cipher->klen1, cipher->order1, mid);
    dct_col_encrypt_d72(mid, len, cipher->klen2, cipher->order2, out);
    return DOUBLE_COLUMNAR_TRANSPOSITION_D72_OK;
}

double_columnar_transposition_d72_err_t double_columnar_transposition_d72_decrypt(const double_columnar_transposition_d72_t* cipher, const char* in, size_t len, char* out) {
    if (cipher == NULL || out == NULL) return DOUBLE_COLUMNAR_TRANSPOSITION_D72_ERR_NULL;
    if (in == NULL && len != 0U) return DOUBLE_COLUMNAR_TRANSPOSITION_D72_ERR_NULL;
    if (cipher->ready != 1U) return DOUBLE_COLUMNAR_TRANSPOSITION_D72_ERR_INVALID;
    if (len > DOUBLE_COLUMNAR_TRANSPOSITION_D72_MAX_TEXT) return DOUBLE_COLUMNAR_TRANSPOSITION_D72_ERR_BOUNDS;
    char src[DOUBLE_COLUMNAR_TRANSPOSITION_D72_MAX_TEXT];
    for (size_t i = 0U; i < len; ++i) {
        int v = dct_letter_d72(in[i]);
        if (v < 0) return DOUBLE_COLUMNAR_TRANSPOSITION_D72_ERR_INVALID;
        src[i] = (char)('A' + v);
    }
    char mid[DOUBLE_COLUMNAR_TRANSPOSITION_D72_MAX_TEXT];
    dct_col_decrypt_d72(src, len, cipher->klen2, cipher->order2, mid);
    dct_col_decrypt_d72(mid, len, cipher->klen1, cipher->order1, out);
    return DOUBLE_COLUMNAR_TRANSPOSITION_D72_OK;
}
