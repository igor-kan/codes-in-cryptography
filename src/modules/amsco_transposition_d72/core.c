#include "interface.h"
#include <math.h>
#include <string.h>

static int amsco_letter_d72(char c) {
    if (c >= 'A' && c <= 'Z') return (int)(c - 'A');
    if (c >= 'a' && c <= 'z') return (int)(c - 'a');
    return -1;
}

static size_t amsco_capacity_d72(size_t cells) {
    return (cells / 2U) * 3U + (cells % 2U);
}

static size_t amsco_rows_d72(size_t len, size_t klen) {
    size_t rows = 0U;
    while (amsco_capacity_d72(rows * klen) < len) rows += 1U;
    return rows;
}

amsco_transposition_d72_err_t amsco_transposition_d72_init(amsco_transposition_d72_t* cipher, const char* key, size_t klen) {
    if (cipher == NULL || key == NULL) return AMSCO_TRANSPOSITION_D72_ERR_NULL;
    cipher->ready = 0U;
    if (klen < 1U || klen > AMSCO_TRANSPOSITION_D72_MAX_KEY) return AMSCO_TRANSPOSITION_D72_ERR_BOUNDS;
    uint8_t vals[AMSCO_TRANSPOSITION_D72_MAX_KEY];
    for (size_t i = 0U; i < klen; ++i) {
        int v = amsco_letter_d72(key[i]);
        if (v < 0) return AMSCO_TRANSPOSITION_D72_ERR_INVALID;
        vals[i] = (uint8_t)v;
        cipher->order[i] = (uint8_t)i;
    }
    for (size_t a = 1U; a < klen; ++a) {
        uint8_t tmp = cipher->order[a];
        uint8_t tv = vals[tmp];
        size_t b = a;
        while (b > 0U && vals[cipher->order[b - 1U]] > tv) {
            cipher->order[b] = cipher->order[b - 1U];
            b -= 1U;
        }
        cipher->order[b] = tmp;
    }
    cipher->klen = klen;
    cipher->ready = 1U;
    return AMSCO_TRANSPOSITION_D72_OK;
}

amsco_transposition_d72_err_t amsco_transposition_d72_encrypt(const amsco_transposition_d72_t* cipher, const char* in, size_t len, char* out) {
    if (cipher == NULL || out == NULL) return AMSCO_TRANSPOSITION_D72_ERR_NULL;
    if (in == NULL && len != 0U) return AMSCO_TRANSPOSITION_D72_ERR_NULL;
    if (cipher->ready != 1U) return AMSCO_TRANSPOSITION_D72_ERR_INVALID;
    if (len > AMSCO_TRANSPOSITION_D72_MAX_TEXT) return AMSCO_TRANSPOSITION_D72_ERR_BOUNDS;
    char src[AMSCO_TRANSPOSITION_D72_MAX_TEXT];
    for (size_t i = 0U; i < len; ++i) {
        int v = amsco_letter_d72(in[i]);
        if (v < 0) return AMSCO_TRANSPOSITION_D72_ERR_INVALID;
        src[i] = (char)('A' + v);
    }
    size_t rows = amsco_rows_d72(len, cipher->klen);
    size_t total_cells = rows * cipher->klen;
    if (total_cells > AMSCO_TRANSPOSITION_D72_GRID_MAX) return AMSCO_TRANSPOSITION_D72_ERR_BOUNDS;
    char cells[AMSCO_TRANSPOSITION_D72_GRID_MAX * 2U];
    uint8_t lens[AMSCO_TRANSPOSITION_D72_GRID_MAX];
    memset(cells, 0, sizeof(cells));
    memset(lens, 0, sizeof(lens));
    size_t pos = 0U;
    for (size_t cell = 0U; cell < total_cells; ++cell) {
        size_t want = (cell % 2U == 0U) ? 1U : 2U;
        size_t take = 0U;
        while (take < want && pos < len) {
            cells[cell * 2U + take] = src[pos++];
            take += 1U;
        }
        lens[cell] = (uint8_t)take;
    }
    size_t p = 0U;
    for (size_t oi = 0U; oi < cipher->klen; ++oi) {
        size_t col = (size_t)cipher->order[oi];
        for (size_t row = 0U; row < rows; ++row) {
            size_t cell = row * cipher->klen + col;
            for (size_t k = 0U; k < (size_t)lens[cell]; ++k) {
                out[p++] = cells[cell * 2U + k];
            }
        }
    }
    if (p != len) return AMSCO_TRANSPOSITION_D72_ERR_INVARIANT;
    return AMSCO_TRANSPOSITION_D72_OK;
}

amsco_transposition_d72_err_t amsco_transposition_d72_decrypt(const amsco_transposition_d72_t* cipher, const char* in, size_t len, char* out) {
    if (cipher == NULL || out == NULL) return AMSCO_TRANSPOSITION_D72_ERR_NULL;
    if (in == NULL && len != 0U) return AMSCO_TRANSPOSITION_D72_ERR_NULL;
    if (cipher->ready != 1U) return AMSCO_TRANSPOSITION_D72_ERR_INVALID;
    if (len > AMSCO_TRANSPOSITION_D72_MAX_TEXT) return AMSCO_TRANSPOSITION_D72_ERR_BOUNDS;
    char src[AMSCO_TRANSPOSITION_D72_MAX_TEXT];
    for (size_t i = 0U; i < len; ++i) {
        int v = amsco_letter_d72(in[i]);
        if (v < 0) return AMSCO_TRANSPOSITION_D72_ERR_INVALID;
        src[i] = (char)('A' + v);
    }
    size_t rows = amsco_rows_d72(len, cipher->klen);
    size_t total_cells = rows * cipher->klen;
    if (total_cells > AMSCO_TRANSPOSITION_D72_GRID_MAX) return AMSCO_TRANSPOSITION_D72_ERR_BOUNDS;
    char cells[AMSCO_TRANSPOSITION_D72_GRID_MAX * 2U];
    uint8_t lens[AMSCO_TRANSPOSITION_D72_GRID_MAX];
    memset(cells, 0, sizeof(cells));
    memset(lens, 0, sizeof(lens));
    size_t rem = len;
    for (size_t cell = 0U; cell < total_cells; ++cell) {
        size_t want = (cell % 2U == 0U) ? 1U : 2U;
        size_t take = rem < want ? rem : want;
        lens[cell] = (uint8_t)take;
        rem -= take;
    }
    if (rem != 0U) return AMSCO_TRANSPOSITION_D72_ERR_INVARIANT;
    size_t p = 0U;
    for (size_t oi = 0U; oi < cipher->klen; ++oi) {
        size_t col = (size_t)cipher->order[oi];
        for (size_t row = 0U; row < rows; ++row) {
            size_t cell = row * cipher->klen + col;
            for (size_t k = 0U; k < (size_t)lens[cell]; ++k) {
                if (p >= len) return AMSCO_TRANSPOSITION_D72_ERR_INVARIANT;
                cells[cell * 2U + k] = src[p++];
            }
        }
    }
    if (p != len) return AMSCO_TRANSPOSITION_D72_ERR_INVARIANT;
    size_t q = 0U;
    for (size_t cell = 0U; cell < total_cells; ++cell) {
        for (size_t k = 0U; k < (size_t)lens[cell]; ++k) {
            out[q++] = cells[cell * 2U + k];
        }
    }
    if (q != len) return AMSCO_TRANSPOSITION_D72_ERR_INVARIANT;
    return AMSCO_TRANSPOSITION_D72_OK;
}
