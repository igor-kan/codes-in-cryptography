#include "interface.h"
#include <math.h>
#include <string.h>

static const char adfgvx_alpha_d67[37] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";

static int adfgvx_alpha_index_d67(char ch) {
    for (int i = 0; i < 36; ++i) {
        if (adfgvx_alpha_d67[i] == ch) return i;
    }
    return -1;
}

static int adfgvx_label_index_d67(char ch) {
    static const char labels[7] = "ADFGVX";
    for (int i = 0; i < 6; ++i) {
        if (labels[i] == ch) return i;
    }
    return -1;
}

adfgvx_cipher_d67_err_t adfgvx_cipher_d67_init(adfgvx_cipher_d67_t* cipher, const char* square_key, const char* trans_key) {
    if (cipher == NULL || trans_key == NULL) return ADFGVX_CIPHER_D67_ERR_NULL;
    size_t tl = strlen(trans_key);
    if (tl < 1U || tl > ADFGVX_CIPHER_D67_MAX_KEY) return ADFGVX_CIPHER_D67_ERR_BOUNDS;
    int used[36];
    for (int i = 0; i < 36; ++i) used[i] = 0;
    size_t pos = 0U;
    if (square_key != NULL) {
        for (const char* p = square_key; *p != 0; ++p) {
            char ch = *p;
            if (ch >= 'a' && ch <= 'z') ch = (char)(ch - 32);
            int a = adfgvx_alpha_index_d67(ch);
            if (a >= 0 && used[a] == 0) {
                used[a] = 1;
                cipher->square[pos++] = adfgvx_alpha_d67[a];
            }
        }
    }
    for (int a = 0; a < 36; ++a) {
        if (used[a] == 0) {
            used[a] = 1;
            cipher->square[pos++] = adfgvx_alpha_d67[a];
        }
    }
    if (pos != 36U) return ADFGVX_CIPHER_D67_ERR_INVALID;
    for (int i = 0; i < 256; ++i) cipher->map[i] = -1;
    for (size_t i = 0U; i < 36U; ++i) {
        cipher->map[(unsigned char)cipher->square[i]] = (int16_t)i;
    }
    static const char label_set[7] = "ADFGVX";
    for (size_t i = 0U; i < 6U; ++i) cipher->labels[i] = label_set[i];
    cipher->period = tl;
    for (size_t i = 0U; i < tl; ++i) cipher->key[i] = trans_key[i];
    for (size_t i = 0U; i < tl; ++i) cipher->order[i] = (uint8_t)i;
    for (size_t i = 1U; i < tl; ++i) {
        uint8_t cur = cipher->order[i];
        int64_t j = (int64_t)i - 1;
        while (j >= 0 && cipher->key[cipher->order[j]] > cipher->key[cur]) {
            cipher->order[j + 1] = cipher->order[j];
            --j;
        }
        cipher->order[j + 1] = cur;
    }
    return ADFGVX_CIPHER_D67_OK;
}

adfgvx_cipher_d67_err_t adfgvx_cipher_d67_encrypt(const adfgvx_cipher_d67_t* cipher, const char* in, size_t len, char* out) {
    if (cipher == NULL || out == NULL) return ADFGVX_CIPHER_D67_ERR_NULL;
    if (in == NULL && len != 0U) return ADFGVX_CIPHER_D67_ERR_NULL;
    if (len > ADFGVX_CIPHER_D67_MAX_INPUT) return ADFGVX_CIPHER_D67_ERR_BOUNDS;
    size_t period = cipher->period;
    if (period < 1U) return ADFGVX_CIPHER_D67_ERR_INVALID;
    size_t total = len * 2U;
    char seq[ADFGVX_CIPHER_D67_MAX_CHARS];
    for (size_t i = 0U; i < len; ++i) {
        char ch = in[i];
        if (ch >= 'a' && ch <= 'z') ch = (char)(ch - 32);
        int16_t idx = cipher->map[(unsigned char)ch];
        if (idx < 0) return ADFGVX_CIPHER_D67_ERR_INVALID;
        seq[2U * i] = cipher->labels[idx / 6];
        seq[2U * i + 1U] = cipher->labels[idx % 6];
    }
    size_t rows = (total + period - 1U) / period;
    size_t k = 0U;
    for (size_t oi = 0U; oi < period; ++oi) {
        size_t c = (size_t)cipher->order[oi];
        for (size_t r = 0U; r < rows; ++r) {
            size_t p = r * period + c;
            if (p < total) out[k++] = seq[p];
        }
    }
    if (k != total) return ADFGVX_CIPHER_D67_ERR_INVALID;
    return ADFGVX_CIPHER_D67_OK;
}

adfgvx_cipher_d67_err_t adfgvx_cipher_d67_decrypt(const adfgvx_cipher_d67_t* cipher, const char* in, size_t len, char* out) {
    if (cipher == NULL || out == NULL) return ADFGVX_CIPHER_D67_ERR_NULL;
    if (in == NULL && len != 0U) return ADFGVX_CIPHER_D67_ERR_NULL;
    if ((len & 1U) != 0U) return ADFGVX_CIPHER_D67_ERR_INVALID;
    size_t n = len / 2U;
    if (n > ADFGVX_CIPHER_D67_MAX_INPUT) return ADFGVX_CIPHER_D67_ERR_BOUNDS;
    size_t period = cipher->period;
    if (period < 1U) return ADFGVX_CIPHER_D67_ERR_INVALID;
    size_t rows = (len + period - 1U) / period;
    char grid[ADFGVX_CIPHER_D67_MAX_CHARS];
    size_t k = 0U;
    for (size_t oi = 0U; oi < period; ++oi) {
        size_t c = (size_t)cipher->order[oi];
        for (size_t r = 0U; r < rows; ++r) {
            size_t p = r * period + c;
            if (p < len) grid[p] = in[k++];
        }
    }
    if (k != len) return ADFGVX_CIPHER_D67_ERR_INVALID;
    for (size_t i = 0U; i < n; ++i) {
        int r = adfgvx_label_index_d67(grid[2U * i]);
        int c = adfgvx_label_index_d67(grid[2U * i + 1U]);
        if (r < 0 || c < 0) return ADFGVX_CIPHER_D67_ERR_INVALID;
        out[i] = cipher->square[r * 6 + c];
    }
    return ADFGVX_CIPHER_D67_OK;
}
