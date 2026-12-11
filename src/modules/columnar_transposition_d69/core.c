#include "interface.h"
#include <math.h>
#include <string.h>

static int columnar_letter_d69(char c) {
    if (c >= 'A' && c <= 'Z') return (int)(c - 'A');
    if (c >= 'a' && c <= 'z') return (int)(c - 'a');
    return -1;
}

static size_t columnar_col_len_d69(size_t len, size_t cols, size_t col) {
    if (col >= len) return 0U;
    return (len - 1U - col) / cols + 1U;
}

columnar_transposition_d69_err_t columnar_transposition_d69_init(columnar_transposition_d69_t* cipher, const char* keyword, size_t klen) {
    if (cipher == NULL || keyword == NULL) return COLUMNAR_TRANSPOSITION_D69_ERR_NULL;
    if (klen < 1U || klen > COLUMNAR_TRANSPOSITION_D69_MAX_COLS) return COLUMNAR_TRANSPOSITION_D69_ERR_BOUNDS;
    int rank[COLUMNAR_TRANSPOSITION_D69_MAX_COLS];
    for (size_t i = 0U; i < klen; ++i) {
        int v = columnar_letter_d69(keyword[i]);
        if (v < 0) return COLUMNAR_TRANSPOSITION_D69_ERR_INVALID;
        rank[i] = v;
    }
    bool used[COLUMNAR_TRANSPOSITION_D69_MAX_COLS] = {false};
    for (size_t pos = 0U; pos < klen; ++pos) {
        size_t best = klen;
        for (size_t i = 0U; i < klen; ++i) {
            if (!used[i] && (best == klen || rank[i] < rank[best])) best = i;
        }
        used[best] = true;
        cipher->order[pos] = best;
    }
    cipher->cols = klen;
    return COLUMNAR_TRANSPOSITION_D69_OK;
}

columnar_transposition_d69_err_t columnar_transposition_d69_encrypt(const columnar_transposition_d69_t* cipher, const char* in, size_t len, char* out) {
    if (cipher == NULL || out == NULL) return COLUMNAR_TRANSPOSITION_D69_ERR_NULL;
    if (in == NULL && len != 0U) return COLUMNAR_TRANSPOSITION_D69_ERR_NULL;
    if (len > COLUMNAR_TRANSPOSITION_D69_MAX_TEXT) return COLUMNAR_TRANSPOSITION_D69_ERR_BOUNDS;
    size_t cols = cipher->cols;
    if (cols < 1U || cols > COLUMNAR_TRANSPOSITION_D69_MAX_COLS) return COLUMNAR_TRANSPOSITION_D69_ERR_INVALID;
    size_t k = 0U;
    for (size_t pos = 0U; pos < cols; ++pos) {
        size_t col = cipher->order[pos];
        if (col >= cols) return COLUMNAR_TRANSPOSITION_D69_ERR_INVARIANT;
        for (size_t i = col; i < len; i += cols) out[k++] = in[i];
    }
    return (k == len) ? COLUMNAR_TRANSPOSITION_D69_OK : COLUMNAR_TRANSPOSITION_D69_ERR_INVARIANT;
}

columnar_transposition_d69_err_t columnar_transposition_d69_decrypt(const columnar_transposition_d69_t* cipher, const char* in, size_t len, char* out) {
    if (cipher == NULL || out == NULL) return COLUMNAR_TRANSPOSITION_D69_ERR_NULL;
    if (in == NULL && len != 0U) return COLUMNAR_TRANSPOSITION_D69_ERR_NULL;
    if (len > COLUMNAR_TRANSPOSITION_D69_MAX_TEXT) return COLUMNAR_TRANSPOSITION_D69_ERR_BOUNDS;
    size_t cols = cipher->cols;
    if (cols < 1U || cols > COLUMNAR_TRANSPOSITION_D69_MAX_COLS) return COLUMNAR_TRANSPOSITION_D69_ERR_INVALID;
    size_t starts[COLUMNAR_TRANSPOSITION_D69_MAX_COLS];
    size_t acc = 0U;
    for (size_t pos = 0U; pos < cols; ++pos) {
        size_t col = cipher->order[pos];
        if (col >= cols) return COLUMNAR_TRANSPOSITION_D69_ERR_INVARIANT;
        starts[pos] = acc;
        acc += columnar_col_len_d69(len, cols, col);
    }
    if (acc != len) return COLUMNAR_TRANSPOSITION_D69_ERR_INVARIANT;
    for (size_t i = 0U; i < len; ++i) {
        size_t row = i / cols;
        size_t col = i % cols;
        size_t pos = cols;
        for (size_t p = 0U; p < cols; ++p) {
            if (cipher->order[p] == col) {
                pos = p;
                break;
            }
        }
        if (pos == cols) return COLUMNAR_TRANSPOSITION_D69_ERR_INVARIANT;
        size_t src = starts[pos] + row;
        if (src >= len) return COLUMNAR_TRANSPOSITION_D69_ERR_INVARIANT;
        out[i] = in[src];
    }
    return COLUMNAR_TRANSPOSITION_D69_OK;
}
